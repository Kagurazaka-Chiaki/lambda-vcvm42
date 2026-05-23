#ifndef EVC_SRC_IR_BUILDER_MODULE_BUILDER_HPP
#define EVC_SRC_IR_BUILDER_MODULE_BUILDER_HPP

#include "frontend/ast/program.hpp"
#include "ir/nodes/module.hpp"

namespace evc::ir::builder {

    class ModuleBuilder {
      public:
        [[nodiscard]] auto build(frontend::ast::Program const &unit) const -> nodes::Module;
    };

} // namespace evc::ir::builder

#endif // EVC_SRC_IR_BUILDER_MODULE_BUILDER_HPP
