#ifndef EVC_SRC_FRONTEND_AST_TYPES_HPP
#define EVC_SRC_FRONTEND_AST_TYPES_HPP

#include <cstddef>
#include <memory>
#include <optional>

#include "frontend/ast/node.hpp"

namespace evc::frontend::ast {

    // 类型 AST 节点，描述源码中出现的基础类型、指针类型和数组类型。
    enum class PrimitiveTypeKind {
        Int,
        Float,
        Boolean,
        Void,
        String,
        Error,
    };

    class TypeNode : public AstNode {
      public:
        using AstNode::AstNode;
    };

    class PrimitiveType final : public TypeNode {
      public:
        explicit PrimitiveType(PrimitiveTypeKind kind, support::source::SourceSpan span = {})
            : TypeNode{span}, kind{kind} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitPrimitiveType(*this);
        }

        PrimitiveTypeKind kind;
    };

    class PointerType final : public TypeNode {
      public:
        explicit PointerType(std::unique_ptr<TypeNode> pointee, support::source::SourceSpan span = {})
            : TypeNode{span}, pointee{std::move(pointee)} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitPointerType(*this);
        }

        // 指针指向的元素类型。
        std::unique_ptr<TypeNode> pointee;
    };

    class ArrayType final : public TypeNode {
      public:
        ArrayType(std::unique_ptr<TypeNode> element_type, std::optional<std::size_t> size, support::source::SourceSpan span = {})
            : TypeNode{span}, element_type{std::move(element_type)}, size{size} {}

        void accept(AstVisitor &visitor) const override {
            visitor.visitArrayType(*this);
        }

        // 数组元素类型；size 为空表示源码里没有固定长度。
        std::unique_ptr<TypeNode>  element_type;
        std::optional<std::size_t> size;
    };

} // namespace evc::frontend::ast

#endif // EVC_SRC_FRONTEND_AST_TYPES_HPP
