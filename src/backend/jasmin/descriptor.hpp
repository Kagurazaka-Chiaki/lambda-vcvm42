#ifndef EVC_SRC_BACKEND_JASMIN_DESCRIPTOR_HPP
#define EVC_SRC_BACKEND_JASMIN_DESCRIPTOR_HPP

#include <string>
#include <string_view>

#include "ir/nodes/module.hpp"

namespace evc::backend::jasmin {

    [[nodiscard]] auto descriptor(ir::nodes::Type const &type) -> std::string;
    [[nodiscard]] auto methodDescriptor(ir::nodes::Function const &function) -> std::string;
    [[nodiscard]] auto arrayElementName(ir::nodes::Type const &type) -> std::string_view;

} // namespace evc::backend::jasmin

#endif // EVC_SRC_BACKEND_JASMIN_DESCRIPTOR_HPP
