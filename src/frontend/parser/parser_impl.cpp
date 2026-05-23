#include "frontend/parser/parser_impl.hpp"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "frontend/ast/nodes.hpp"
#include "frontend/scanner/scanner.hpp"
#include "support/diag/diagnostic_engine.hpp"

namespace evc::frontend::parser::detail {

    namespace {

        using evc::frontend::scanner::Token;
        using evc::frontend::scanner::TokenKind;

        class ParserImpl {
          public:
            explicit ParserImpl(evc::support::source::SourceFile const &source)
                : scanner_{source, &diagnostics_} {
                advance();
            }

            // ========================== PROGRAMS ========================
            // 解析整个源文件。
            //
            // Grammar:
            // translation-unit    -> declaration* EOF
            // declaration         -> function-declaration | variable-declaration
            [[nodiscard]] auto parseProgram() -> ast::Program {
                ast::Program unit;
                while (!isAt(TokenKind::EndOfFile)) {
                    if (auto declaration = parseDeclaration()) {
                        unit.declarations.push_back(std::move(declaration));
                        continue;
                    }
                    synchronize();
                }
                return unit;
            }

          private:
            using ParseExpressionFn = std::unique_ptr<ast::Expression> (ParserImpl::*)();

            scanner::Scanner                     scanner_;
            evc::support::diag::DiagnosticEngine diagnostics_;
            Token                                current_{};

            void advance() {
                current_ = scanner_.next();
                while (current_.kind == TokenKind::Error) {
                    report("invalid token");
                    current_ = scanner_.next();
                }
            }

            [[nodiscard]] auto isAt(TokenKind kind) const -> bool {
                return current_.kind == kind;
            }

            [[nodiscard]] auto match(TokenKind kind) -> bool {
                if (!isAt(kind)) {
                    return false;
                }
                advance();
                return true;
            }

            auto consume(TokenKind kind, std::string_view message) -> Token {
                auto const token = current_;
                if (isAt(kind)) {
                    advance();
                    return token;
                }
                report(message);
                return token;
            }

            void report(std::string_view message) {
                diagnostics_.report(current_.span, std::string{message});
            }

            void synchronize() {
                while (!isAt(TokenKind::EndOfFile)) {
                    if (match(TokenKind::Semicolon)) {
                        return;
                    }
                    if (isAt(TokenKind::RightBrace)) {
                        return;
                    }
                    if (isDeclarationStart(current_.kind)) {
                        return;
                    }
                    advance();
                }
            }

            [[nodiscard]] static auto isDeclarationStart(TokenKind kind) -> bool {
                return kind == TokenKind::Int || kind == TokenKind::Float ||
                       kind == TokenKind::Boolean || kind == TokenKind::Void;
            }

            [[nodiscard]] static auto primitiveKind(TokenKind kind) -> ast::PrimitiveTypeKind {
                switch (kind) {
                    case TokenKind::Int:
                        return ast::PrimitiveTypeKind::Int;
                    case TokenKind::Float:
                        return ast::PrimitiveTypeKind::Float;
                    case TokenKind::Boolean:
                        return ast::PrimitiveTypeKind::Boolean;
                    case TokenKind::Void:
                        return ast::PrimitiveTypeKind::Void;
                    default:
                        return ast::PrimitiveTypeKind::Error;
                }
            }

            [[nodiscard]] static auto operatorText(TokenKind kind) -> std::string_view {
                switch (kind) {
                    case TokenKind::Plus:
                        return "+";
                    case TokenKind::Minus:
                        return "-";
                    case TokenKind::Star:
                        return "*";
                    case TokenKind::Slash:
                        return "/";
                    case TokenKind::Not:
                        return "!";
                    case TokenKind::NotEqual:
                        return "!=";
                    case TokenKind::Equal:
                        return "=";
                    case TokenKind::EqualEqual:
                        return "==";
                    case TokenKind::Less:
                        return "<";
                    case TokenKind::LessEqual:
                        return "<=";
                    case TokenKind::Greater:
                        return ">";
                    case TokenKind::GreaterEqual:
                        return ">=";
                    case TokenKind::AndAnd:
                        return "&&";
                    case TokenKind::OrOr:
                        return "||";
                    case TokenKind::Ampersand:
                        return "&";
                    default:
                        return "?";
                }
            }

            [[nodiscard]] static auto literalKind(TokenKind kind) -> ast::LiteralKind {
                switch (kind) {
                    case TokenKind::IntLiteral:
                        return ast::LiteralKind::Int;
                    case TokenKind::FloatLiteral:
                        return ast::LiteralKind::Float;
                    case TokenKind::BooleanLiteral:
                        return ast::LiteralKind::Boolean;
                    case TokenKind::StringLiteral:
                        return ast::LiteralKind::String;
                    default:
                        return ast::LiteralKind::Unknown;
                }
            }

            [[nodiscard]] static auto parseArraySize(Token const &token) -> std::optional<std::size_t> {
                if (token.kind != TokenKind::IntLiteral || token.spelling.empty()) {
                    return std::nullopt;
                }

                std::size_t value = 0;
                for (auto const character: token.spelling) {
                    if (character < '0' || character > '9') {
                        return std::nullopt;
                    }
                    value = (value * 10U) + static_cast<std::size_t>(character - '0');
                }
                return value;
            }

            // ========================== TYPES ========================
            // 解析基础类型和指针后缀。
            //
            // Grammar:
            // type                -> ( "int" | "float" | "boolean" | "void" ) pointer-suffix
            // pointer-suffix      -> "*"*
            [[nodiscard]] auto parseType() -> std::unique_ptr<ast::TypeNode> {
                if (!isDeclarationStart(current_.kind)) {
                    report("expected type");
                    return std::make_unique<ast::PrimitiveType>(ast::PrimitiveTypeKind::Error, current_.span);
                }

                auto const type_token = current_;
                advance();
                auto type = std::make_unique<ast::PrimitiveType>(primitiveKind(type_token.kind), type_token.span);
                return parsePointerSuffix(std::move(type));
            }

            [[nodiscard]] auto parsePointerSuffix(std::unique_ptr<ast::TypeNode> type)
                -> std::unique_ptr<ast::TypeNode> {
                while (match(TokenKind::Star)) {
                    type = std::make_unique<ast::PointerType>(std::move(type));
                }
                return type;
            }

            // 解析数组声明后缀。
            //
            // Grammar:
            // array-suffix        -> ( "[" INTLITERAL? "]" )*
            [[nodiscard]] auto parseArraySuffix(std::unique_ptr<ast::TypeNode> type)
                -> std::unique_ptr<ast::TypeNode> {
                while (match(TokenKind::LeftBracket)) {
                    std::optional<std::size_t> size;
                    if (isAt(TokenKind::IntLiteral)) {
                        size = parseArraySize(current_);
                        advance();
                    }
                    consume(TokenKind::RightBracket, "expected ']' after array declarator");
                    type = std::make_unique<ast::ArrayType>(std::move(type), size);
                }
                return type;
            }

            // ========================== DECLARATIONS ========================
            // 解析顶层声明，按标识符后的 token 区分函数和变量。
            //
            // Grammar:
            // declaration         -> type identifier function-declaration-tail
            //                     | type identifier variable-declaration-tail
            [[nodiscard]] auto parseDeclaration() -> std::unique_ptr<ast::Declaration> {
                auto       type = parseType();
                auto const name = consume(TokenKind::Identifier, "expected declaration name");

                if (match(TokenKind::LeftParen)) {
                    return parseFunctionDeclaration(std::move(type), name);
                }

                return parseVariableDeclarationRest(std::move(type), name, true);
            }

            // 解析函数声明尾部，支持函数原型和函数定义。
            //
            // Grammar:
            // function-declaration-tail -> "(" parameters ")" ( ";" | compound-statement )
            [[nodiscard]] auto parseFunctionDeclaration(std::unique_ptr<ast::TypeNode> return_type, Token const &name)
                -> std::unique_ptr<ast::FunctionDecl> {
                auto parameters = parseParameters();
                consume(TokenKind::RightParen, "expected ')' after function parameters");

                if (match(TokenKind::Semicolon)) {
                    return std::make_unique<ast::FunctionDecl>(name.spelling, std::move(return_type), std::move(parameters), nullptr, true, name.span);
                }

                auto body = parseCompoundStatement();
                return std::make_unique<ast::FunctionDecl>(name.spelling, std::move(return_type), std::move(parameters), std::move(body), false, name.span);
            }

            // 解析函数参数列表。
            //
            // Grammar:
            // parameters          -> empty
            //                     | "void"
            //                     | parameter ( "," parameter )*
            [[nodiscard]] auto parseParameters() -> std::vector<std::unique_ptr<ast::ParameterDecl>> {
                std::vector<std::unique_ptr<ast::ParameterDecl>> parameters;
                if (isAt(TokenKind::RightParen)) {
                    return parameters;
                }

                if (isAt(TokenKind::Void)) {
                    auto const void_token = current_;
                    advance();
                    if (isAt(TokenKind::RightParen)) {
                        return parameters;
                    }
                    auto type = std::make_unique<ast::PrimitiveType>(ast::PrimitiveTypeKind::Void, void_token.span);
                    parameters.push_back(parseParameter(std::move(type)));
                } else {
                    parameters.push_back(parseParameter(parseType()));
                }

                while (match(TokenKind::Comma)) {
                    parameters.push_back(parseParameter(parseType()));
                }
                return parameters;
            }

            [[nodiscard]] auto parseParameter(std::unique_ptr<ast::TypeNode> type)
                -> std::unique_ptr<ast::ParameterDecl> {
                type            = parsePointerSuffix(std::move(type));
                auto const name = consume(TokenKind::Identifier, "expected parameter name");
                type            = parseArraySuffix(std::move(type));
                return std::make_unique<ast::ParameterDecl>(name.spelling, std::move(type), name.span);
            }

            // 解析变量声明尾部，包含数组后缀和可选初始化表达式。
            //
            // Grammar:
            // variable-declaration-tail -> array-suffix ( "=" expression )? ";"
            [[nodiscard]] auto parseVariableDeclarationRest(std::unique_ptr<ast::TypeNode> type, Token const &name, bool consume_semicolon)
                -> std::unique_ptr<ast::VariableDecl> {
                type = parseArraySuffix(std::move(type));

                std::unique_ptr<ast::Expression> initializer;
                if (match(TokenKind::Equal)) {
                    initializer = parseExpression();
                }

                if (consume_semicolon) {
                    consume(TokenKind::Semicolon, "expected ';' after variable declaration");
                }

                return std::make_unique<ast::VariableDecl>(name.spelling, std::move(type), std::move(initializer), name.span);
            }

            [[nodiscard]] auto parseLocalDeclaration() -> std::unique_ptr<ast::VariableDecl> {
                auto       type = parseType();
                auto const name = consume(TokenKind::Identifier, "expected local variable name");
                return parseVariableDeclarationRest(std::move(type), name, true);
            }

            // ======================= STATEMENTS ======================================
            // 解析复合语句代码块。
            //
            // Grammar:
            // compound-statement  -> "{" ( local-declaration | statement )* "}"
            [[nodiscard]] auto parseCompoundStatement() -> std::unique_ptr<ast::CompoundStmt> {
                auto const start = consume(TokenKind::LeftBrace, "expected '{' to start block");
                auto       block = std::make_unique<ast::CompoundStmt>(start.span);

                while (!isAt(TokenKind::RightBrace) && !isAt(TokenKind::EndOfFile)) {
                    if (isDeclarationStart(current_.kind)) {
                        block->locals.push_back(parseLocalDeclaration());
                    } else {
                        block->statements.push_back(parseStatement());
                    }
                }

                consume(TokenKind::RightBrace, "expected '}' after block");
                return block;
            }

            // 解析任意语句。
            //
            // Grammar:
            // statement           -> compound-statement
            //                     | if-statement
            //                     | while-statement
            //                     | for-statement
            //                     | "break" ";"
            //                     | "continue" ";"
            //                     | return-statement
            //                     | ";"
            //                     | expression-statement
            [[nodiscard]] auto parseStatement() -> std::unique_ptr<ast::Statement> {
                if (isAt(TokenKind::LeftBrace)) {
                    return parseCompoundStatement();
                }
                if (match(TokenKind::If)) {
                    return parseIfStatement();
                }
                if (match(TokenKind::While)) {
                    return parseWhileStatement();
                }
                if (match(TokenKind::For)) {
                    return parseForStatement();
                }
                if (match(TokenKind::Break)) {
                    auto const span = current_.span;
                    consume(TokenKind::Semicolon, "expected ';' after break");
                    return std::make_unique<ast::BreakStmt>(span);
                }
                if (match(TokenKind::Continue)) {
                    auto const span = current_.span;
                    consume(TokenKind::Semicolon, "expected ';' after continue");
                    return std::make_unique<ast::ContinueStmt>(span);
                }
                if (match(TokenKind::Return)) {
                    return parseReturnStatement();
                }
                if (match(TokenKind::Semicolon)) {
                    return std::make_unique<ast::EmptyStmt>();
                }
                return parseExpressionStatement();
            }

            // 解析 if/else 语句。
            //
            // Grammar:
            // if-statement        -> "if" "(" expression ")" statement ( "else" statement )?
            [[nodiscard]] auto parseIfStatement() -> std::unique_ptr<ast::IfStmt> {
                consume(TokenKind::LeftParen, "expected '(' after if");
                auto condition = parseExpression();
                consume(TokenKind::RightParen, "expected ')' after if condition");
                auto                            then_branch = parseStatement();
                std::unique_ptr<ast::Statement> else_branch;
                if (match(TokenKind::Else)) {
                    else_branch = parseStatement();
                }
                return std::make_unique<ast::IfStmt>(std::move(condition), std::move(then_branch), std::move(else_branch));
            }

            // 解析 while 循环语句。
            //
            // Grammar:
            // while-statement     -> "while" "(" expression ")" statement
            [[nodiscard]] auto parseWhileStatement() -> std::unique_ptr<ast::WhileStmt> {
                consume(TokenKind::LeftParen, "expected '(' after while");
                auto condition = parseExpression();
                consume(TokenKind::RightParen, "expected ')' after while condition");
                return std::make_unique<ast::WhileStmt>(std::move(condition), parseStatement());
            }

            // 解析 for 循环语句。
            //
            // Grammar:
            // for-statement       -> "for" "(" expression? ";" expression? ";" expression? ")" statement
            [[nodiscard]] auto parseForStatement() -> std::unique_ptr<ast::ForStmt> {
                consume(TokenKind::LeftParen, "expected '(' after for");

                std::unique_ptr<ast::Expression> initializer;
                if (!isAt(TokenKind::Semicolon)) {
                    initializer = parseExpression();
                }
                consume(TokenKind::Semicolon, "expected ';' after for initializer");

                std::unique_ptr<ast::Expression> condition;
                if (!isAt(TokenKind::Semicolon)) {
                    condition = parseExpression();
                }
                consume(TokenKind::Semicolon, "expected ';' after for condition");

                std::unique_ptr<ast::Expression> increment;
                if (!isAt(TokenKind::RightParen)) {
                    increment = parseExpression();
                }
                consume(TokenKind::RightParen, "expected ')' after for increment");

                return std::make_unique<ast::ForStmt>(std::move(initializer), std::move(condition), std::move(increment), parseStatement());
            }

            // 解析 return 语句。
            //
            // Grammar:
            // return-statement    -> "return" expression? ";"
            [[nodiscard]] auto parseReturnStatement() -> std::unique_ptr<ast::ReturnStmt> {
                std::unique_ptr<ast::Expression> value;
                if (!isAt(TokenKind::Semicolon)) {
                    value = parseExpression();
                }
                consume(TokenKind::Semicolon, "expected ';' after return");
                return std::make_unique<ast::ReturnStmt>(std::move(value));
            }

            // 解析表达式语句。
            //
            // Grammar:
            // expression-statement -> expression ";"
            [[nodiscard]] auto parseExpressionStatement() -> std::unique_ptr<ast::ExpressionStmt> {
                auto expression = parseExpression();
                consume(TokenKind::Semicolon, "expected ';' after expression");
                return std::make_unique<ast::ExpressionStmt>(std::move(expression));
            }

            // ======================= EXPRESSIONS =====================================
            // 解析表达式入口；优先级由下方各层函数递增实现。
            //
            // Grammar:
            // expression                -> assignment-expression
            // assignment-expression     -> logical-or-expression ( "=" assignment-expression )?
            // logical-or-expression     -> logical-and-expression ( "||" logical-and-expression )*
            // logical-and-expression    -> equality-expression ( "&&" equality-expression )*
            // equality-expression       -> relational-expression ( ( "==" | "!=" ) relational-expression )*
            // relational-expression     -> additive-expression ( ( "<" | "<=" | ">" | ">=" ) additive-expression )*
            // additive-expression       -> multiplicative-expression ( ( "+" | "-" ) multiplicative-expression )*
            // multiplicative-expression -> unary-expression ( ( "*" | "/" ) unary-expression )*
            // unary-expression          -> ( "!" | "-" | "+" | "*" | "&" ) unary-expression
            //                           | postfix-expression
            [[nodiscard]] auto parseExpression() -> std::unique_ptr<ast::Expression> {
                return parseAssignment();
            }

            [[nodiscard]] auto parseAssignment() -> std::unique_ptr<ast::Expression> {
                auto target = parseLogicalOr();
                if (match(TokenKind::Equal)) {
                    return std::make_unique<ast::AssignExpr>(std::move(target), parseAssignment());
                }
                return target;
            }

            [[nodiscard]] auto parseLogicalOr() -> std::unique_ptr<ast::Expression> {
                auto expression = parseLogicalAnd();
                while (isAt(TokenKind::OrOr)) {
                    expression = parseBinaryRest(std::move(expression), &ParserImpl::parseLogicalAnd);
                }
                return expression;
            }

            [[nodiscard]] auto parseLogicalAnd() -> std::unique_ptr<ast::Expression> {
                auto expression = parseEquality();
                while (isAt(TokenKind::AndAnd)) {
                    expression = parseBinaryRest(std::move(expression), &ParserImpl::parseEquality);
                }
                return expression;
            }

            [[nodiscard]] auto parseEquality() -> std::unique_ptr<ast::Expression> {
                auto expression = parseRelational();
                while (isAt(TokenKind::EqualEqual) || isAt(TokenKind::NotEqual)) {
                    expression = parseBinaryRest(std::move(expression), &ParserImpl::parseRelational);
                }
                return expression;
            }

            [[nodiscard]] auto parseRelational() -> std::unique_ptr<ast::Expression> {
                auto expression = parseAdditive();
                while (isAt(TokenKind::Less) || isAt(TokenKind::LessEqual) ||
                       isAt(TokenKind::Greater) || isAt(TokenKind::GreaterEqual)) {
                    expression = parseBinaryRest(std::move(expression), &ParserImpl::parseAdditive);
                }
                return expression;
            }

            [[nodiscard]] auto parseAdditive() -> std::unique_ptr<ast::Expression> {
                auto expression = parseMultiplicative();
                while (isAt(TokenKind::Plus) || isAt(TokenKind::Minus)) {
                    expression = parseBinaryRest(std::move(expression), &ParserImpl::parseMultiplicative);
                }
                return expression;
            }

            [[nodiscard]] auto parseMultiplicative() -> std::unique_ptr<ast::Expression> {
                auto expression = parseUnary();
                while (isAt(TokenKind::Star) || isAt(TokenKind::Slash)) {
                    expression = parseBinaryRest(std::move(expression), &ParserImpl::parseUnary);
                }
                return expression;
            }

            [[nodiscard]] auto parseBinaryRest(std::unique_ptr<ast::Expression> left, ParseExpressionFn next)
                -> std::unique_ptr<ast::Expression> {
                auto const op = current_.kind;
                advance();
                return std::make_unique<ast::BinaryExpr>(std::string{operatorText(op)}, std::move(left), (this->*next)());
            }

            [[nodiscard]] auto parseUnary() -> std::unique_ptr<ast::Expression> {
                if (isAt(TokenKind::Not) || isAt(TokenKind::Minus) || isAt(TokenKind::Plus) ||
                    isAt(TokenKind::Star) || isAt(TokenKind::Ampersand)) {
                    auto const op = current_.kind;
                    advance();
                    return std::make_unique<ast::UnaryExpr>(std::string{operatorText(op)}, parseUnary());
                }
                return parsePostfix();
            }

            // 解析后缀表达式，例如数组访问和函数调用。
            //
            // Grammar:
            // postfix-expression  -> primary-expression array-access*
            // array-access        -> "[" expression "]"
            // primary-expression  -> identifier call-arguments?
            // call-arguments      -> "(" arguments ")"
            [[nodiscard]] auto parsePostfix() -> std::unique_ptr<ast::Expression> {
                auto expression = parsePrimary();

                while (true) {
                    if (match(TokenKind::LeftBracket)) {
                        auto index = parseExpression();
                        consume(TokenKind::RightBracket, "expected ']' after array index");
                        expression = std::make_unique<ast::ArrayAccessExpr>(std::move(expression), std::move(index));
                        continue;
                    }

                    break;
                }

                return expression;
            }

            // 解析函数调用实参列表。
            //
            // Grammar:
            // arguments           -> empty
            //                     | expression ( "," expression )*
            [[nodiscard]] auto parseArguments() -> std::vector<std::unique_ptr<ast::Expression>> {
                std::vector<std::unique_ptr<ast::Expression>> arguments;
                if (isAt(TokenKind::RightParen)) {
                    return arguments;
                }

                do {
                    arguments.push_back(parseExpression());
                } while (match(TokenKind::Comma));

                return arguments;
            }

            // 解析基础表达式。
            //
            // Grammar:
            // primary-expression  -> identifier
            //                     | INTLITERAL
            //                     | FLOATLITERAL
            //                     | BOOLLITERAL
            //                     | STRINGLITERAL
            //                     | "(" expression ")"
            //                     | "{" ( expression ( "," expression )* )? "}"
            [[nodiscard]] auto parsePrimary() -> std::unique_ptr<ast::Expression> {
                if (isAt(TokenKind::Identifier)) {
                    auto const token = current_;
                    advance();
                    if (match(TokenKind::LeftParen)) {
                        auto arguments = parseArguments();
                        consume(TokenKind::RightParen, "expected ')' after arguments");
                        return std::make_unique<ast::CallExpr>(token.spelling, std::move(arguments), token.span);
                    }
                    return std::make_unique<ast::VarExpr>(token.spelling, token.span);
                }

                if (isAt(TokenKind::IntLiteral) || isAt(TokenKind::FloatLiteral) ||
                    isAt(TokenKind::BooleanLiteral) || isAt(TokenKind::StringLiteral)) {
                    auto const token = current_;
                    advance();
                    return std::make_unique<ast::LiteralExpr>(token.spelling, token.span, literalKind(token.kind));
                }

                if (match(TokenKind::LeftParen)) {
                    auto expression = parseExpression();
                    consume(TokenKind::RightParen, "expected ')' after expression");
                    return expression;
                }

                if (match(TokenKind::LeftBrace)) {
                    auto initializer = std::make_unique<ast::ArrayInitExpr>();
                    if (!isAt(TokenKind::RightBrace)) {
                        do {
                            initializer->elements.push_back(parseExpression());
                        } while (match(TokenKind::Comma));
                    }
                    consume(TokenKind::RightBrace, "expected '}' after array initializer");
                    return initializer;
                }

                report("expected expression");
                auto const token = current_;
                if (!isAt(TokenKind::EndOfFile)) {
                    advance();
                }
                return std::make_unique<ast::LiteralExpr>("", token.span);
            }
        };


    } // namespace

    auto parseProgram(evc::support::source::SourceFile const &source) -> ast::Program {
        ParserImpl parser{source};
        return parser.parseProgram();
    }

} // namespace evc::frontend::parser::detail
