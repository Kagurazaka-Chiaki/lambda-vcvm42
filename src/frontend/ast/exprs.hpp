#ifndef EVC_SRC_FRONTEND_AST_EXPRS_HPP
#define EVC_SRC_FRONTEND_AST_EXPRS_HPP

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "frontend/ast/node.hpp"

namespace evc::frontend::ast {

    // 表达式 AST 节点，描述可求值的源码片段。
    enum class LiteralKind {
        Int,
        Float,
        Boolean,
        String,
        Unknown,
    };

    class Expression : public AstNode {
      public:
        using AstNode::AstNode;
    };

    class UnaryExpr final : public Expression {
      public:
        UnaryExpr(std::string op, std::unique_ptr<Expression> operand, support::source::SourceSpan span = {})
            : Expression{span}, op{std::move(op)}, operand{std::move(operand)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitUnaryExpr(*this);
        }

        std::string                 op;
        std::unique_ptr<Expression> operand;
    };

    class BinaryExpr final : public Expression {
      public:
        BinaryExpr(std::string op, std::unique_ptr<Expression> left, std::unique_ptr<Expression> right, support::source::SourceSpan span = {})
            : Expression{span}, op{std::move(op)}, left{std::move(left)}, right{std::move(right)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitBinaryExpr(*this);
        }

        std::string                 op;
        std::unique_ptr<Expression> left;
        std::unique_ptr<Expression> right;
    };

    class AssignExpr final : public Expression {
      public:
        AssignExpr(std::unique_ptr<Expression> target, std::unique_ptr<Expression> value, support::source::SourceSpan span = {})
            : Expression{span}, target{std::move(target)}, value{std::move(value)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitAssignExpr(*this);
        }

        std::unique_ptr<Expression> target;
        std::unique_ptr<Expression> value;
    };

    class CallExpr final : public Expression {
      public:
        explicit CallExpr(std::string callee, std::vector<std::unique_ptr<Expression>> arguments = {}, support::source::SourceSpan span = {})
            : Expression{span}, callee{std::move(callee)}, arguments{std::move(arguments)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitCallExpr(*this);
        }

        std::string                              callee;
        std::vector<std::unique_ptr<Expression>> arguments;
    };

    class ArrayAccessExpr final : public Expression {
      public:
        ArrayAccessExpr(std::unique_ptr<Expression> base, std::unique_ptr<Expression> index, support::source::SourceSpan span = {})
            : Expression{span}, base{std::move(base)}, index{std::move(index)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitArrayAccessExpr(*this);
        }

        std::unique_ptr<Expression> base;
        std::unique_ptr<Expression> index;
    };

    class VarExpr final : public Expression {
      public:
        explicit VarExpr(std::string name, support::source::SourceSpan span = {})
            : Expression{span}, name{std::move(name)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitVarExpr(*this);
        }

        std::string name;
    };

    class LiteralExpr final : public Expression {
      public:
        explicit LiteralExpr(std::string value, support::source::SourceSpan span = {}, LiteralKind literal_kind = LiteralKind::Unknown)
            : Expression{span}, value{std::move(value)}, literal_kind{literal_kind} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitLiteralExpr(*this);
        }

        // 字面量原始文本和已经识别出的字面量类别。
        std::string value;
        LiteralKind literal_kind = LiteralKind::Unknown;
    };

    class ArrayInitExpr final : public Expression {
      public:
        using Expression::Expression;

        void accept(AstVisitor &visitor) const override {
            visitor.visitArrayInitExpr(*this);
        }

        std::vector<std::unique_ptr<Expression>> elements;
    };

} // namespace evc::frontend::ast

#endif // EVC_SRC_FRONTEND_AST_EXPRS_HPP
