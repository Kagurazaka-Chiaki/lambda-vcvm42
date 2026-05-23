#ifndef EVC_SRC_FRONTEND_AST_DECLS_HPP
#define EVC_SRC_FRONTEND_AST_DECLS_HPP

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "frontend/ast/exprs.hpp"
#include "frontend/ast/types.hpp"

namespace evc::frontend::ast {

    class Statement : public AstNode {
      public:
        using AstNode::AstNode;
    };

    // 声明 AST 节点，描述程序顶层声明、函数参数和变量声明。
    class Declaration : public AstNode {
      public:
        Declaration(std::string name, support::source::SourceSpan span = {})
            : AstNode{span}
            , name{std::move(name)} {}

        std::string name;
    };

    class ParameterDecl final : public Declaration {
      public:
        ParameterDecl(std::string name, std::unique_ptr<TypeNode> type, support::source::SourceSpan span = {})
            : Declaration{std::move(name), span}
            , type{std::move(type)} {}

        void accept(AstVisitor &visitor) const override { visitor.visitParameterDecl(*this); }

        std::unique_ptr<TypeNode> type;
    };

    class VariableDecl final : public Declaration {
      public:
        VariableDecl(
            std::string                 name,
            std::unique_ptr<TypeNode>   type,
            std::unique_ptr<Expression> initializer = nullptr,
            support::source::SourceSpan span        = {}
        )
            : Declaration{std::move(name), span}
            , type{std::move(type)}
            , initializer{std::move(initializer)} {}

        void accept(AstVisitor &visitor) const override { visitor.visitVariableDecl(*this); }

        std::unique_ptr<TypeNode>   type;
        std::unique_ptr<Expression> initializer;
    };

    class FunctionDecl final : public Declaration {
      public:
        FunctionDecl(
            std::string                                 name,
            std::unique_ptr<TypeNode>                   return_type,
            std::vector<std::unique_ptr<ParameterDecl>> parameters   = {},
            std::unique_ptr<Statement>                  body         = nullptr,
            bool                                        is_prototype = false,
            support::source::SourceSpan                 span         = {}
        )
            : Declaration{std::move(name), span}
            , return_type{std::move(return_type)}
            , parameters{std::move(parameters)}
            , body{std::move(body)}
            , is_prototype{is_prototype} {}

        void accept(AstVisitor &visitor) const override { visitor.visitFunctionDecl(*this); }

        std::unique_ptr<TypeNode>                   return_type;
        std::vector<std::unique_ptr<ParameterDecl>> parameters;
        // 为空表示函数原型；非空表示函数定义的函数体。
        std::unique_ptr<Statement> body;
        bool                       is_prototype = false;
    };

} // namespace evc::frontend::ast

#endif // EVC_SRC_FRONTEND_AST_DECLS_HPP
