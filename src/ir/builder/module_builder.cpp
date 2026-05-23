#include "ir/builder/module_builder.hpp"

#include "ir/builder/module_builder_internal.hpp"

namespace evc::ir::builder {

    auto ModuleBuilder::build(frontend::ast::Program const &unit) const -> nodes::Module {
        return detail::Builder{}.build(unit);
    }

} // namespace evc::ir::builder
