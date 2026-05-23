#ifndef EVC_SRC_FRONTEND_AST_STMTS_HPP
#define EVC_SRC_FRONTEND_AST_STMTS_HPP

#include <memory>
#include <utility>
#include <vector>

#include "frontend/ast/decls.hpp"
#include "frontend/ast/exprs.hpp"

namespace evc::frontend::ast {

    // 具体语句 AST 节点，描述控制流、代码块、返回语句和表达式语句。

    class CompoundStmt final : public Statement {
      public:
        using Statement::Statement;

        void accept(AstVisitor &visitor) const override {
            visitor.visitCompoundStmt(*this);
        }

        // 代码块内的局部变量声明和普通语句。
        std::vector<std::unique_ptr<VariableDecl>> locals;
        std::vector<std::unique_ptr<Statement>>    statements;
    };

    class IfStmt final : public Statement {
      public:
        IfStmt(std::unique_ptr<Expression> condition, std::unique_ptr<Statement> then_branch, std::unique_ptr<Statement> else_branch = nullptr, support::source::SourceSpan span = {})
            : Statement{span}, condition{std::move(condition)}, then_branch{std::move(then_branch)}, else_branch{std::move(else_branch)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitIfStmt(*this);
        }

        std::unique_ptr<Expression> condition;
        std::unique_ptr<Statement>  then_branch;
        std::unique_ptr<Statement>  else_branch;
    };

    class WhileStmt final : public Statement {
      public:
        WhileStmt(std::unique_ptr<Expression> condition, std::unique_ptr<Statement> body, support::source::SourceSpan span = {})
            : Statement{span}, condition{std::move(condition)}, body{std::move(body)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitWhileStmt(*this);
        }

        std::unique_ptr<Expression> condition;
        std::unique_ptr<Statement>  body;
    };

    class ForStmt final : public Statement {
      public:
        ForStmt(std::unique_ptr<Expression> initializer, std::unique_ptr<Expression> condition, std::unique_ptr<Expression> increment, std::unique_ptr<Statement> body, support::source::SourceSpan span = {})
            : Statement{span}, initializer{std::move(initializer)}, condition{std::move(condition)}, increment{std::move(increment)}, body{std::move(body)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitForStmt(*this);
        }

        std::unique_ptr<Expression> initializer;
        std::unique_ptr<Expression> condition;
        std::unique_ptr<Expression> increment;
        std::unique_ptr<Statement>  body;
    };

    class BreakStmt final : public Statement {
      public:
        using Statement::Statement;

        void accept(AstVisitor &visitor) const override {
            visitor.visitBreakStmt(*this);
        }
    };

    class ContinueStmt final : public Statement {
      public:
        using Statement::Statement;

        void accept(AstVisitor &visitor) const override {
            visitor.visitContinueStmt(*this);
        }
    };

    class ReturnStmt final : public Statement {
      public:
        explicit ReturnStmt(std::unique_ptr<Expression> value = nullptr, support::source::SourceSpan span = {})
            : Statement{span}, value{std::move(value)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitReturnStmt(*this);
        }

        std::unique_ptr<Expression> value;
    };

    class ExpressionStmt final : public Statement {
      public:
        explicit ExpressionStmt(std::unique_ptr<Expression> expression = nullptr, support::source::SourceSpan span = {})
            : Statement{span}, expression{std::move(expression)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitExpressionStmt(*this);
        }

        std::unique_ptr<Expression> expression;
    };

    class EmptyStmt final : public Statement {
      public:
        using Statement::Statement;

        void accept(AstVisitor &visitor) const override {
            visitor.visitEmptyStmt(*this);
        }
    };

} // namespace evc::frontend::ast

#endif // EVC_SRC_FRONTEND_AST_STMTS_HPP
