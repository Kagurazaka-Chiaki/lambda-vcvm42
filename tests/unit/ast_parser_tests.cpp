#include <memory>
#include <utility>
#include <vector>

#include "doctest.h"

#include "frontend/ast/nodes.hpp"
#include "frontend/parser/parser.hpp"
#include "support/source/source_file.hpp"

#include "test_support.hpp"

TEST_CASE("ast owns declaration and type nodes") {
    using namespace evc::frontend::ast;

    Program unit;
    unit.module_name = "sample";

    auto                                        return_type = std::make_unique<PrimitiveType>(PrimitiveTypeKind::Int);
    std::vector<std::unique_ptr<ParameterDecl>> parameters;
    parameters.push_back(
        std::make_unique<ParameterDecl>(
            "value",
            std::make_unique<PointerType>(std::make_unique<PrimitiveType>(PrimitiveTypeKind::Float))
        )
    );

    auto body = std::make_unique<CompoundStmt>();
    body->locals.push_back(
        std::make_unique<VariableDecl>(
            "items",
            std::make_unique<ArrayType>(std::make_unique<PrimitiveType>(PrimitiveTypeKind::Boolean), 3U)
        )
    );
    body->statements.push_back(std::make_unique<ReturnStmt>(std::make_unique<LiteralExpr>("0")));

    unit.declarations.push_back(
        std::make_unique<FunctionDecl>("main", std::move(return_type), std::move(parameters), std::move(body))
    );

    CHECK(unit.declarations.size() == 1);
    if (unit.declarations.empty()) { return; }
    auto const &function = static_cast<FunctionDecl const &>(*unit.declarations.front());
    CHECK(function.name == "main");
    CHECK(function.parameters.size() == 1);
    CHECK(function.body != nullptr);
}

TEST_CASE("ast visitor hooks dispatch representative nodes") {
    struct CountingVisitor final : evc::frontend::ast::AstVisitor {
        int variables = 0;
        int binary    = 0;

        void visitVariableDecl(evc::frontend::ast::VariableDecl const &) override { ++variables; }

        void visitBinaryExpr(evc::frontend::ast::BinaryExpr const &) override { ++binary; }
    };

    CountingVisitor                  visitor;
    evc::frontend::ast::VariableDecl variable{
        "x",
        std::make_unique<evc::frontend::ast::PrimitiveType>(evc::frontend::ast::PrimitiveTypeKind::Int),
    };
    evc::frontend::ast::BinaryExpr expression{
        "+",
        std::make_unique<evc::frontend::ast::VarExpr>("x"),
        std::make_unique<evc::frontend::ast::LiteralExpr>("1"),
    };

    variable.accept(visitor);
    expression.accept(visitor);

    CHECK(visitor.variables == 1);
    CHECK(visitor.binary == 1);
}

TEST_CASE("parser builds declarations and types") {
    using namespace evc::frontend::ast;

    auto unit = evc::tests::parseSource("int global[4]; float* scale(int value, boolean flags[]) { return value; }");

    CHECK(unit.declarations.size() == 2);
    if (unit.declarations.size() != 2) { return; }
    auto const *global = dynamic_cast<VariableDecl const *>(unit.declarations[0].get());
    CHECK(global != nullptr);
    if (global == nullptr) { return; }
    CHECK(global->name == "global");
    CHECK(dynamic_cast<ArrayType const *>(global->type.get()) != nullptr);

    auto const *function = dynamic_cast<FunctionDecl const *>(unit.declarations[1].get());
    CHECK(function != nullptr);
    if (function == nullptr) { return; }
    CHECK(function->name == "scale");
    CHECK(function->parameters.size() == 2);
    CHECK(dynamic_cast<PointerType const *>(function->return_type.get()) != nullptr);
    CHECK(function->body != nullptr);
    if (function->body == nullptr) { return; }
    auto const *body = dynamic_cast<CompoundStmt const *>(function->body.get());
    CHECK(body != nullptr);
    if (body == nullptr) { return; }
    CHECK(body->statements.size() == 1);
    if (body->statements.empty()) { return; }
    CHECK(dynamic_cast<ReturnStmt const *>(body->statements.front().get()) != nullptr);
}

TEST_CASE("parser builds statements and expression precedence") {
    using namespace evc::frontend::ast;

    auto unit = evc::tests::parseSource(R"(
        void main() {
            int i;
            i = 1 + 2 * 3;
            while (i < 10) {
                if (i == 5) break; else continue;
            }
            for (i = 0; i < 4; i = i + 1) ;
        }
    )");

    CHECK(unit.declarations.size() == 1);
    if (unit.declarations.empty()) { return; }
    auto const *function = dynamic_cast<FunctionDecl const *>(unit.declarations.front().get());
    CHECK(function != nullptr);
    if (function == nullptr) { return; }
    auto const *body = dynamic_cast<CompoundStmt const *>(function->body.get());
    CHECK(body != nullptr);
    if (body == nullptr) { return; }
    CHECK(body->locals.size() == 1);
    CHECK(body->statements.size() == 3);
    if (body->statements.size() != 3) { return; }

    auto const *assignment_statement = dynamic_cast<ExpressionStmt const *>(body->statements[0].get());
    CHECK(assignment_statement != nullptr);
    if (assignment_statement == nullptr) { return; }
    auto const *assignment = dynamic_cast<AssignExpr const *>(assignment_statement->expression.get());
    CHECK(assignment != nullptr);
    if (assignment == nullptr) { return; }
    auto const *addition = dynamic_cast<BinaryExpr const *>(assignment->value.get());
    CHECK(addition != nullptr);
    if (addition == nullptr) { return; }
    CHECK(addition->op == "+");
    CHECK(dynamic_cast<BinaryExpr const *>(addition->right.get()) != nullptr);

    CHECK(dynamic_cast<WhileStmt const *>(body->statements[1].get()) != nullptr);
    CHECK(dynamic_cast<ForStmt const *>(body->statements[2].get()) != nullptr);
}

TEST_CASE("parser builds identifier call expressions") {
    using namespace evc::frontend::ast;

    auto unit = evc::tests::parseSource(R"(
        void main() {
            foo(1, true);
        }
    )");

    CHECK(unit.declarations.size() == 1);
    if (unit.declarations.empty()) { return; }
    auto const *function = dynamic_cast<FunctionDecl const *>(unit.declarations.front().get());
    CHECK(function != nullptr);
    if (function == nullptr) { return; }
    auto const *body = dynamic_cast<CompoundStmt const *>(function->body.get());
    CHECK(body != nullptr);
    if (body == nullptr) { return; }
    CHECK(body->statements.size() == 1);
    if (body->statements.empty()) { return; }
    auto const *statement = dynamic_cast<ExpressionStmt const *>(body->statements.front().get());
    CHECK(statement != nullptr);
    if (statement == nullptr) { return; }
    auto const *call = dynamic_cast<CallExpr const *>(statement->expression.get());
    CHECK(call != nullptr);
    if (call == nullptr) { return; }
    CHECK(call->callee == "foo");
    CHECK(call->arguments.size() == 2);
}

TEST_CASE("parser accepts public sample fixture") {
    auto const                       path = evc::tests::fixturePath("parser/basic.vc");
    evc::support::source::SourceFile source{.path = path.string(), .text = evc::tests::readText(path)};
    evc::frontend::parser::Parser    parser;
    auto                             unit = parser.parse(source);

    CHECK(unit.declarations.size() == 2);
    CHECK(unit.module_name == "basic");
}
