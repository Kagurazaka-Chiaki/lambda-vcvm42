#ifndef EVC_SRC_FRONTEND_AST_PROGRAM_HPP
#define EVC_SRC_FRONTEND_AST_PROGRAM_HPP

#include <memory>
#include <string>
#include <vector>

#include "frontend/ast/decls.hpp"

namespace evc::frontend::ast {

    // 一份 VC 源文件解析后的顶层 AST 节点。
    // 它保存整个程序的顶层声明，例如全局变量声明和函数声明。
    struct Program final : AstNode {
        // 当前生成 Jasmin 时使用的默认模块/类名。
        std::string module_name{"main"};

        // 程序顶层声明列表；AST 节点所有权由 Program 统一持有。
        std::vector<std::unique_ptr<Declaration>> declarations;

        // 交给 visitor 访问，供语义检查、IR 构建等阶段遍历 AST。
        void accept(AstVisitor &visitor) const override {
            visitor.visitProgram(*this);
        }
    };

} // namespace evc::frontend::ast

#endif // EVC_SRC_FRONTEND_AST_PROGRAM_HPP
