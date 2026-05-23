#ifndef EVC_SRC_FRONTEND_AST_NODE_HPP
#define EVC_SRC_FRONTEND_AST_NODE_HPP

#include "frontend/ast/visitor.hpp"
#include "support/source/source_file.hpp"

namespace evc::frontend::ast {

    class AstNode {
      public:
        explicit AstNode(support::source::SourceSpan span = {}) : span_{span} {}

        virtual ~AstNode() = default;

        [[nodiscard]] auto span() const -> support::source::SourceSpan {
            return span_;
        }

        virtual void accept(AstVisitor &visitor) const = 0;

      private:
        support::source::SourceSpan span_{};
    };

} // namespace evc::frontend::ast

#endif // EVC_SRC_FRONTEND_AST_NODE_HPP
