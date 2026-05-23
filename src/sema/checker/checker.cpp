#include "sema/checker/checker.hpp"

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "frontend/ast/nodes.hpp"
#include "sema/checker/error_message.hpp"
#include "sema/checker/standard_environment.hpp"
#include "sema/types/type_system.hpp"

namespace evc::sema::checker {

    namespace {

        using evc::frontend::ast::ArrayAccessExpr;
        using evc::frontend::ast::ArrayInitExpr;
        using evc::frontend::ast::ArrayType;
        using evc::frontend::ast::AssignExpr;
        using evc::frontend::ast::AstVisitor;
        using evc::frontend::ast::BinaryExpr;
        using evc::frontend::ast::BreakStmt;
        using evc::frontend::ast::CallExpr;
        using evc::frontend::ast::CompoundStmt;
        using evc::frontend::ast::ContinueStmt;
        using evc::frontend::ast::Declaration;
        using evc::frontend::ast::EmptyStmt;
        using evc::frontend::ast::Expression;
        using evc::frontend::ast::ExpressionStmt;
        using evc::frontend::ast::ForStmt;
        using evc::frontend::ast::FunctionDecl;
        using evc::frontend::ast::IfStmt;
        using evc::frontend::ast::LiteralExpr;
        using evc::frontend::ast::LiteralKind;
        using evc::frontend::ast::ParameterDecl;
        using evc::frontend::ast::Program;
        using evc::frontend::ast::ReturnStmt;
        using evc::frontend::ast::Statement;
        using evc::frontend::ast::UnaryExpr;
        using evc::frontend::ast::VarExpr;
        using evc::frontend::ast::VariableDecl;
        using evc::frontend::ast::WhileStmt;
        using evc::sema::types::Type;
        using evc::sema::types::TypeKind;
        using evc::sema::types::TypeSystem;

        struct ParameterInfo {
            std::string name;
            Type        type;
        };

        struct Symbol {
            std::string                name;
            Type                       type;
            bool                       is_function  = false;
            bool                       is_prototype = false;
            std::vector<ParameterInfo> parameters;
        };

        struct ExprInfo {
            Type          type                  = TypeSystem::primitive(TypeKind::Error);
            bool          lvalue                = false;
            bool          is_array_reference    = false;
            bool          is_array_initializer  = false;
            std::size_t   array_element_count   = 0;
            bool          is_function_reference = false;
            Symbol const *symbol                = nullptr;
        };

        class ScopedSymbols {
          public:
            ScopedSymbols() {
                openScope();
            }

            void openScope() {
                scopes_.emplace_back();
            }

            void closeScope() {
                if (scopes_.size() > 1) {
                    scopes_.pop_back();
                }
            }

            [[nodiscard]] auto currentContains(std::string_view name) const -> bool {
                return !scopes_.empty() && scopes_.back().contains(std::string{name});
            }

            auto insert(Symbol symbol) -> Symbol const * {
                auto      &scope          = scopes_.back();
                auto const name           = symbol.name;
                auto [iterator, inserted] = scope.insert_or_assign(name, std::move(symbol));
                (void) inserted;
                return &iterator->second;
            }

            [[nodiscard]] auto lookup(std::string_view name) const -> Symbol const * {
                auto const key = std::string{name};
                for (auto scope = scopes_.rbegin(); scope != scopes_.rend(); ++scope) {
                    if (auto const iterator = scope->find(key); iterator != scope->end()) {
                        return &iterator->second;
                    }
                }
                return nullptr;
            }

          private:
            std::vector<std::unordered_map<std::string, Symbol>> scopes_;
        };

        class SemanticPass final : public AstVisitor {
          public:
            explicit SemanticPass(std::vector<Diagnostic> &diagnostics) : diagnostics_{diagnostics} {
                establishStandardEnvironment();
            }

            void check(Program const &unit) {
                unit.accept(*this);
            }

            // Grammar:
            // program -> ( function-decl | var-decl )*
            void visitProgram(Program const &unit) override {
                for (auto const &declaration: unit.declarations) {
                    declaration->accept(*this);
                }

                auto const *main_symbol = symbols_.lookup("main");
                if (main_symbol == nullptr || !main_symbol->is_function) {
                    report(unit.span(), ErrorMessage::MissingMain);
                    return;
                }

                if (!main_symbol->type.is(TypeKind::Int)) {
                    report(unit.span(), ErrorMessage::MainReturnTypeNotInt);
                }
            }

          private:
            std::vector<Diagnostic> &diagnostics_;
            ScopedSymbols            symbols_;
            FunctionDecl const      *current_function_    = nullptr;
            Type                     current_return_type_ = TypeSystem::primitive(TypeKind::Void);
            int                      loop_depth_          = 0;
            ExprInfo                 current_expression_{};
            std::optional<Type>      expected_expression_;
            bool                     current_compound_is_function_body_ = false;

            void report(evc::support::source::SourceSpan span, ErrorMessage error, std::string detail = {}) {
                auto const  spec    = errorMessageSpec(error);
                std::string message = std::string{spec.message};
                if (!detail.empty()) {
                    message += ": " + detail;
                }
                diagnostics_.push_back({.span = span, .code = std::string{spec.code}, .message = std::move(message)});
            }

            void establishStandardEnvironment() {
                for (auto const &function: standardEnvironmentFunctions()) {
                    std::vector<ParameterInfo> parameters;
                    parameters.reserve(function.parameters.size());
                    for (auto const &parameter: function.parameters) {
                        parameters.push_back(ParameterInfo{.name = std::string{parameter.name}, .type = TypeSystem::primitive(parameter.type)});
                    }
                    insertBuiltin(std::string{function.name}, TypeSystem::primitive(function.return_type), std::move(parameters));
                }
            }

            void insertBuiltin(std::string name, Type return_type, std::vector<ParameterInfo> parameters) {
                symbols_.insert(Symbol{.name = std::move(name), .type = std::move(return_type), .is_function = true, .is_prototype = false, .parameters = std::move(parameters)});
            }

            [[nodiscard]] static auto declarationType(VariableDecl const &declaration) -> Type {
                return TypeSystem::fromAst(*declaration.type);
            }

            [[nodiscard]] static auto declarationType(ParameterDecl const &declaration) -> Type {
                return TypeSystem::fromAst(*declaration.type);
            }

            [[nodiscard]] static auto declarationType(FunctionDecl const &declaration) -> Type {
                return TypeSystem::fromAst(*declaration.return_type);
            }

            [[nodiscard]] static auto parameterInfos(FunctionDecl const &function)
                -> std::vector<ParameterInfo> {
                std::vector<ParameterInfo> parameters;
                parameters.reserve(function.parameters.size());
                for (auto const &parameter: function.parameters) {
                    parameters.push_back(ParameterInfo{.name = parameter->name, .type = declarationType(*parameter)});
                }
                return parameters;
            }

            [[nodiscard]] static auto sameSignature(Symbol const &existing, FunctionDecl const &function) -> bool {
                if (!existing.is_function) {
                    return false;
                }
                auto const return_type = TypeSystem::fromAst(*function.return_type);
                if (!existing.type.equals(return_type) ||
                    existing.parameters.size() != function.parameters.size()) {
                    return false;
                }
                for (std::size_t index = 0; index < function.parameters.size(); ++index) {
                    if (!existing.parameters[index].type.equals(declarationType(*function.parameters[index]))) {
                        return false;
                    }
                }
                return true;
            }

            // Grammar:
            // function-decl -> type identifier "(" proper-para-list? ")" compound-stmt
            void visitFunctionDecl(FunctionDecl const &function) override {
                if (symbols_.currentContains(function.name)) {
                    auto const *existing = symbols_.lookup(function.name);
                    if (existing == nullptr || !sameSignature(*existing, function) || !existing->is_prototype) {
                        report(function.span(), ErrorMessage::IdentifierRedeclared, function.name);
                    }
                }

                symbols_.insert(Symbol{.name = function.name, .type = TypeSystem::fromAst(*function.return_type), .is_function = true, .is_prototype = function.is_prototype, .parameters = parameterInfos(function)});

                if (function.is_prototype || function.body == nullptr) {
                    return;
                }

                auto const *previous_function    = current_function_;
                auto const  previous_return_type = current_return_type_;
                current_function_                = &function;
                current_return_type_             = TypeSystem::fromAst(*function.return_type);

                symbols_.openScope();
                for (auto const &parameter: function.parameters) {
                    parameter->accept(*this);
                }
                checkStatement(*function.body, true);

                if (!current_return_type_.is(TypeKind::Void) && !statementReturns(*function.body)) {
                    report(function.span(), ErrorMessage::MissingReturnStatement);
                }

                symbols_.closeScope();
                current_function_    = previous_function;
                current_return_type_ = previous_return_type;
            }

            // Grammar:
            // parameter-decl -> type identifier
            void visitParameterDecl(ParameterDecl const &parameter) override {
                auto const type = declarationType(parameter);
                if (symbols_.currentContains(parameter.name)) {
                    report(parameter.span(), ErrorMessage::IdentifierRedeclared, parameter.name);
                }
                symbols_.insert(Symbol{.name = parameter.name, .type = type, .is_function = false, .is_prototype = false, .parameters = {}});
                (void) validateDeclaredType(type, parameter.name, parameter.span(), true);
            }

            // Grammar:
            // var-decl -> type identifier ("=" initialiser)? ";"
            void visitVariableDecl(VariableDecl const &variable) override {
                auto const type = declarationType(variable);
                if (symbols_.currentContains(variable.name)) {
                    report(variable.span(), ErrorMessage::IdentifierRedeclared, variable.name);
                }
                symbols_.insert(Symbol{.name = variable.name, .type = type, .is_function = false, .is_prototype = false, .parameters = {}});

                if (!validateDeclaredType(type, variable.name, variable.span(), false)) {
                    return;
                }

                if (variable.initializer == nullptr) {
                    return;
                }

                if (type.is(TypeKind::Array)) {
                    checkArrayInitializer(type, variable.name, variable.span(), *variable.initializer);
                    return;
                }

                auto const initializer = checkExpression(*variable.initializer, type);
                if (initializer.is_array_initializer) {
                    report(variable.initializer->span(), ErrorMessage::InvalidInitialiserArrayForScalar);
                    return;
                }

                if (!type.assignableFrom(initializer.type)) {
                    report(variable.initializer->span(), ErrorMessage::IncompatibleTypeForAssignment);
                }
            }

            [[nodiscard]] auto validateDeclaredType(Type const &type, std::string const &name, evc::support::source::SourceSpan span, bool is_parameter) -> bool {
                if (type.is(TypeKind::Void)) {
                    report(span, ErrorMessage::IdentifierDeclaredVoid, name);
                    return false;
                }
                if (type.is(TypeKind::Array)) {
                    auto const element = type.elementType();
                    if (element.is(TypeKind::Void)) {
                        report(span, ErrorMessage::IdentifierDeclaredVoidArray, name);
                        return false;
                    }
                    if (!is_parameter && !type.array_size.has_value()) {
                        report(span, ErrorMessage::ArraySizeMissing, name);
                        return false;
                    }
                }
                return true;
            }

            void checkArrayInitializer(Type const &array_type, std::string const &name, evc::support::source::SourceSpan span, Expression const &initializer) {
                auto const initializer_info = checkExpression(initializer, array_type);
                if (!initializer_info.is_array_initializer) {
                    report(span, ErrorMessage::InvalidInitialiserScalarForArray, name);
                    return;
                }

                if (array_type.array_size.has_value() &&
                    initializer_info.array_element_count > *array_type.array_size) {
                    report(span, ErrorMessage::ExcessElementsInArrayInitialiser, name);
                }
            }

            void checkStatement(Statement const &statement, bool function_body = false) {
                auto const previous_function_body  = current_compound_is_function_body_;
                current_compound_is_function_body_ = function_body;
                statement.accept(*this);
                current_compound_is_function_body_ = previous_function_body;
            }

            // Grammar:
            // compound-stmt -> "{" var-decl* stmt* "}"
            void visitCompoundStmt(CompoundStmt const &compound) override {
                auto const is_function_body = current_compound_is_function_body_;
                if (!is_function_body) {
                    symbols_.openScope();
                }

                for (auto const &local: compound.locals) {
                    local->accept(*this);
                }

                auto unreachable_reported = false;
                auto after_return         = false;
                for (auto const &statement: compound.statements) {
                    if (after_return && !unreachable_reported) {
                        report(statement->span(), ErrorMessage::StatementsNotReached);
                        unreachable_reported = true;
                    }
                    checkStatement(*statement);
                    if (isImmediateReturn(*statement)) {
                        after_return = true;
                    }
                }

                if (!is_function_body) {
                    symbols_.closeScope();
                }
            }

            // Grammar:
            // if-stmt -> if "(" expr ")" stmt ( else stmt )?
            void visitIfStmt(IfStmt const &if_stmt) override {
                auto const condition = checkExpression(*if_stmt.condition);
                if (!condition.type.is(TypeKind::Boolean) && !condition.type.is(TypeKind::Error)) {
                    report(if_stmt.condition->span(), ErrorMessage::IfConditionalNotBoolean);
                }
                checkStatement(*if_stmt.then_branch);
                if (if_stmt.else_branch != nullptr) {
                    checkStatement(*if_stmt.else_branch);
                }
            }

            // Grammar:
            // while-stmt -> while "(" expr ")" stmt
            void visitWhileStmt(WhileStmt const &while_stmt) override {
                auto const condition = checkExpression(*while_stmt.condition);
                if (!condition.type.is(TypeKind::Boolean) && !condition.type.is(TypeKind::Error)) {
                    report(while_stmt.condition->span(), ErrorMessage::WhileConditionalNotBoolean);
                }
                ++loop_depth_;
                checkStatement(*while_stmt.body);
                --loop_depth_;
            }

            // Grammar:
            // for-stmt -> for "(" expr? ";" expr? ";" expr? ")" stmt
            void visitForStmt(ForStmt const &for_stmt) override {
                if (for_stmt.initializer != nullptr) {
                    (void) checkExpression(*for_stmt.initializer);
                }
                if (for_stmt.condition != nullptr) {
                    auto const condition = checkExpression(*for_stmt.condition);
                    if (!condition.type.is(TypeKind::Boolean) && !condition.type.is(TypeKind::Error)) {
                        report(for_stmt.condition->span(), ErrorMessage::ForConditionalNotBoolean);
                    }
                }
                if (for_stmt.increment != nullptr) {
                    (void) checkExpression(*for_stmt.increment);
                }
                ++loop_depth_;
                checkStatement(*for_stmt.body);
                --loop_depth_;
            }

            // Grammar:
            // break-stmt -> break ";"
            void visitBreakStmt(BreakStmt const &statement) override {
                if (loop_depth_ == 0) {
                    report(statement.span(), ErrorMessage::BreakNotInLoop);
                }
            }

            // Grammar:
            // continue-stmt -> continue ";"
            void visitContinueStmt(ContinueStmt const &statement) override {
                if (loop_depth_ == 0) {
                    report(statement.span(), ErrorMessage::ContinueNotInLoop);
                }
            }

            // Grammar:
            // return-stmt -> return expr? ";"
            void visitReturnStmt(ReturnStmt const &return_stmt) override {
                if (current_function_ == nullptr) {
                    return;
                }

                if (return_stmt.value == nullptr) {
                    if (!current_return_type_.is(TypeKind::Void)) {
                        report(return_stmt.span(), ErrorMessage::IncompatibleTypeForReturn);
                    }
                    return;
                }

                auto const value = checkExpression(*return_stmt.value, current_return_type_);
                if (current_return_type_.is(TypeKind::Void) ||
                    !current_return_type_.assignableFrom(value.type)) {
                    report(return_stmt.span(), ErrorMessage::IncompatibleTypeForReturn);
                }
            }

            // Grammar:
            // expr-stmt -> expr? ";"
            void visitExpressionStmt(ExpressionStmt const &expression_stmt) override {
                if (expression_stmt.expression != nullptr) {
                    (void) checkExpression(*expression_stmt.expression);
                }
            }

            void visitEmptyStmt(EmptyStmt const &) override {}

            class ImmediateReturnVisitor final : public AstVisitor {
              public:
                void visitReturnStmt(ReturnStmt const &) override {
                    result = true;
                }

                bool result = false;
            };

            [[nodiscard]] static auto isImmediateReturn(Statement const &statement) -> bool {
                ImmediateReturnVisitor visitor;
                statement.accept(visitor);
                return visitor.result;
            }

            class StatementReturnsVisitor final : public AstVisitor {
              public:
                [[nodiscard]] static auto check(Statement const &statement) -> bool {
                    StatementReturnsVisitor visitor;
                    statement.accept(visitor);
                    return visitor.result;
                }

                void visitReturnStmt(ReturnStmt const &) override {
                    result = true;
                }

                void visitCompoundStmt(CompoundStmt const &compound) override {
                    for (auto const &child: compound.statements) {
                        if (check(*child)) {
                            result = true;
                            return;
                        }
                    }
                }

                void visitIfStmt(IfStmt const &if_stmt) override {
                    result = if_stmt.else_branch != nullptr && check(*if_stmt.then_branch) &&
                             check(*if_stmt.else_branch);
                }

                bool result = false;
            };

            [[nodiscard]] static auto statementReturns(Statement const &statement) -> bool {
                return StatementReturnsVisitor::check(statement);
            }

            [[nodiscard]] auto checkExpression(Expression const &expression, std::optional<Type> expected = std::nullopt) -> ExprInfo {
                auto const previous_expected   = expected_expression_;
                auto const previous_expression = current_expression_;

                expected_expression_ = std::move(expected);
                current_expression_  = {};
                expression.accept(*this);

                auto result          = current_expression_;
                expected_expression_ = previous_expected;
                current_expression_  = previous_expression;
                return result;
            }

            // Grammar:
            // literal -> int-literal | float-literal | boolean-literal | string-literal
            void visitLiteralExpr(LiteralExpr const &literal) override {
                switch (literal.literal_kind) {
                    case LiteralKind::Int:
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::Int)};
                        return;
                    case LiteralKind::Float:
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::Float)};
                        return;
                    case LiteralKind::Boolean:
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::Boolean)};
                        return;
                    case LiteralKind::String:
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::String)};
                        return;
                    case LiteralKind::Unknown:
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::Error)};
                        return;
                }
                current_expression_ = {};
            }

            // Grammar:
            // var-expr -> identifier
            void visitVarExpr(VarExpr const &variable) override {
                auto const *symbol = symbols_.lookup(variable.name);
                if (symbol == nullptr) {
                    report(variable.span(), ErrorMessage::IdentifierUndeclared, variable.name);
                    current_expression_ = {};
                    return;
                }

                ExprInfo info{.type = symbol->type, .lvalue = !symbol->is_function && !symbol->type.is(TypeKind::Array), .is_array_reference = symbol->type.is(TypeKind::Array), .is_function_reference = symbol->is_function, .symbol = symbol};

                auto const array_allowed = expected_expression_.has_value() &&
                                           (expected_expression_->is(TypeKind::Array) ||
                                            (expected_expression_->is(TypeKind::Pointer) &&
                                             pointerMatchesArray(*expected_expression_, symbol->type)));
                if (symbol->is_function || (symbol->type.is(TypeKind::Array) && !array_allowed)) {
                    report(variable.span(), ErrorMessage::ArrayFunctionAsScalar, variable.name);
                }

                current_expression_ = info;
            }

            // Grammar:
            // assign-expr -> var-expr "=" expr
            void visitAssignExpr(AssignExpr const &assignment) override {
                auto       left  = checkExpression(*assignment.target);
                auto const right = checkExpression(*assignment.value, left.type);

                if (!left.lvalue) {
                    report(assignment.span(), ErrorMessage::InvalidLvalueInAssignment);
                    current_expression_ = {.type = TypeSystem::primitive(TypeKind::Error)};
                    return;
                }

                if (!left.type.assignableFrom(right.type) && !pointerMatchesArray(left.type, right.type)) {
                    report(assignment.span(), ErrorMessage::IncompatibleTypeForAssignment);
                    current_expression_ = {.type = TypeSystem::primitive(TypeKind::Error)};
                    return;
                }

                current_expression_ = {.type = left.type};
            }

            // Grammar:
            // binary-expr -> expr binary-operator expr
            void visitBinaryExpr(BinaryExpr const &binary) override {
                auto const left  = checkExpression(*binary.left);
                auto const right = checkExpression(*binary.right);

                if (left.type.is(TypeKind::Error) || right.type.is(TypeKind::Error)) {
                    current_expression_ = {};
                    return;
                }

                if (binary.op == "+" || binary.op == "-" || binary.op == "*" || binary.op == "/") {
                    if (left.type.isNumeric() && right.type.isNumeric()) {
                        auto const result   = (left.type.is(TypeKind::Float) || right.type.is(TypeKind::Float))
                                                ? TypeKind::Float
                                                : TypeKind::Int;
                        current_expression_ = {.type = TypeSystem::primitive(result)};
                        return;
                    }
                } else if (binary.op == "<" || binary.op == "<=" || binary.op == ">" || binary.op == ">=") {
                    if (left.type.isNumeric() && right.type.isNumeric()) {
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::Boolean)};
                        return;
                    }
                } else if (binary.op == "&&" || binary.op == "||") {
                    if (left.type.is(TypeKind::Boolean) && right.type.is(TypeKind::Boolean)) {
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::Boolean)};
                        return;
                    }
                } else if (binary.op == "==" || binary.op == "!=") {
                    if ((left.type.isNumeric() && right.type.isNumeric()) ||
                        (left.type.is(TypeKind::Boolean) && right.type.is(TypeKind::Boolean))) {
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::Boolean)};
                        return;
                    }
                }

                report(binary.span(), ErrorMessage::IncompatibleTypeForBinaryOperator, binary.op);
                current_expression_ = {};
            }

            // Grammar:
            // unary-expr -> "+" unary-expr
            //             | "-" unary-expr
            //             | "!" unary-expr
            //             | "&" unary-expr
            //             | "*" unary-expr
            //             | primary-expr
            void visitUnaryExpr(UnaryExpr const &unary) override {
                auto const operand = checkExpression(*unary.operand);
                if (operand.type.is(TypeKind::Error)) {
                    current_expression_ = {};
                    return;
                }

                if (unary.op == "+" || unary.op == "-") {
                    if (operand.type.isNumeric()) {
                        current_expression_ = {.type = operand.type};
                        return;
                    }
                } else if (unary.op == "!") {
                    if (operand.type.is(TypeKind::Boolean)) {
                        current_expression_ = {.type = TypeSystem::primitive(TypeKind::Boolean)};
                        return;
                    }
                } else if (unary.op == "&") {
                    if (operand.lvalue && (operand.type.is(TypeKind::Int) || operand.type.is(TypeKind::Float) ||
                                           operand.type.is(TypeKind::Boolean))) {
                        current_expression_ = {.type = TypeSystem::pointerTo(operand.type)};
                        return;
                    }
                } else if (unary.op == "*") {
                    if (operand.type.is(TypeKind::Pointer)) {
                        current_expression_ = {.type = operand.type.elementType(), .lvalue = true};
                        return;
                    }
                }

                report(unary.span(), ErrorMessage::IncompatibleTypeForUnaryOperator);
                current_expression_ = {};
            }

            // Grammar:
            // call-expr -> identifier "(" arg-list? ")"
            void visitCallExpr(CallExpr const &call) override {
                auto const *symbol = symbols_.lookup(call.callee);
                if (symbol == nullptr) {
                    report(call.span(), ErrorMessage::IdentifierUndeclared, call.callee);
                    for (auto const &argument: call.arguments) {
                        (void) checkExpression(*argument);
                    }
                    current_expression_ = {};
                    return;
                }

                if (!symbol->is_function) {
                    report(call.span(), ErrorMessage::ScalarArrayAsFunction, call.callee);
                    for (auto const &argument: call.arguments) {
                        (void) checkExpression(*argument);
                    }
                    current_expression_ = {};
                    return;
                }

                auto const shared_count = std::min(symbol->parameters.size(), call.arguments.size());
                for (std::size_t index = 0; index < shared_count; ++index) {
                    auto const &formal     = symbol->parameters[index];
                    auto const  actual     = checkExpression(*call.arguments[index], formal.type);
                    auto const  compatible = formal.type.assignableFrom(actual.type) ||
                                             pointerMatchesArray(formal.type, actual.type) ||
                                             arrayMatchesArray(formal.type, actual.type);
                    if (!compatible) {
                        report(call.arguments[index]->span(), ErrorMessage::WrongTypeForActualParameter, formal.name);
                    }
                }

                if (call.arguments.size() < symbol->parameters.size()) {
                    report(call.span(), ErrorMessage::TooFewActualParameters);
                } else if (call.arguments.size() > symbol->parameters.size()) {
                    for (std::size_t index = symbol->parameters.size(); index < call.arguments.size(); ++index) {
                        (void) checkExpression(*call.arguments[index]);
                    }
                    report(call.arguments[symbol->parameters.size()]->span(), ErrorMessage::TooManyActualParameters);
                }

                current_expression_ = {.type = symbol->type};
            }

            // Grammar:
            // array-expr -> expr "[" expr "]"
            void visitArrayAccessExpr(ArrayAccessExpr const &access) override {
                auto const base  = checkExpression(*access.base, TypeSystem::arrayOf(TypeSystem::primitive(TypeKind::Error), std::nullopt));
                auto const index = checkExpression(*access.index);

                if (!base.type.is(TypeKind::Array) && !base.type.is(TypeKind::Pointer)) {
                    report(access.span(), ErrorMessage::ScalarFunctionAsArray);
                    current_expression_ = {};
                    return;
                }

                if (!index.type.is(TypeKind::Int) && !index.type.is(TypeKind::Error)) {
                    report(access.index->span(), ErrorMessage::ArraySubscriptNotInteger);
                    current_expression_ = {};
                    return;
                }

                current_expression_ = {.type = base.type.elementType(), .lvalue = true};
            }

            // Grammar:
            // array-init-expr -> "{" expr-list? "}"
            void visitArrayInitExpr(ArrayInitExpr const &initializer) override {
                current_expression_ = {
                    .type                 = TypeSystem::primitive(TypeKind::Error),
                    .is_array_initializer = true,
                    .array_element_count  = initializer.elements.size(),
                };

                if (!expected_expression_.has_value() || !expected_expression_->is(TypeKind::Array)) {
                    for (auto const &element: initializer.elements) {
                        (void) checkExpression(*element);
                    }
                    return;
                }

                auto const element_type = expected_expression_->elementType();
                for (auto const &element_expression: initializer.elements) {
                    auto const element = checkExpression(*element_expression, element_type);
                    if (!element_type.assignableFrom(element.type)) {
                        report(element_expression->span(), ErrorMessage::WrongTypeForArrayInitialiser);
                    }
                }
            }

            [[nodiscard]] static auto pointerMatchesArray(Type const &pointer_type, Type const &array_type) -> bool {
                return pointer_type.is(TypeKind::Pointer) && array_type.is(TypeKind::Array) &&
                       pointer_type.elementType().equals(array_type.elementType());
            }

            [[nodiscard]] static auto arrayMatchesArray(Type const &formal, Type const &actual) -> bool {
                return formal.is(TypeKind::Array) && actual.is(TypeKind::Array) &&
                       formal.elementType().equals(actual.elementType());
            }
        };

    } // namespace

    auto Checker::check(frontend::ast::Program const &unit) const -> bool {
        diagnostics_.clear();
        SemanticPass pass{diagnostics_};
        pass.check(unit);
        return diagnostics_.empty();
    }

    auto Checker::diagnostics() const -> std::vector<Diagnostic> const & {
        return diagnostics_;
    }

} // namespace evc::sema::checker
