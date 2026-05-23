#ifndef EVC_SRC_BACKEND_JASMIN_OPCODE_HPP
#define EVC_SRC_BACKEND_JASMIN_OPCODE_HPP

#include <string_view>

#include "ir/nodes/module.hpp"

namespace evc::backend::jasmin {

    [[nodiscard]] auto loadOpcode(ir::nodes::Type const &type) -> std::string_view;
    [[nodiscard]] auto storeOpcode(ir::nodes::Type const &type) -> std::string_view;
    [[nodiscard]] auto indexedLoadOpcode(ir::nodes::Type const &type, int slot) -> std::string_view;
    [[nodiscard]] auto indexedStoreOpcode(ir::nodes::Type const &type, int slot) -> std::string_view;
    [[nodiscard]] auto arrayLoadOpcode(ir::nodes::Type const &element_type) -> std::string_view;
    [[nodiscard]] auto arrayStoreOpcode(ir::nodes::Type const &element_type) -> std::string_view;
    [[nodiscard]] auto returnOpcode(ir::nodes::Type const &type) -> std::string_view;
    [[nodiscard]] auto compareOpcode(std::string_view op) -> std::string_view;
    [[nodiscard]] auto floatCompareOpcode(std::string_view op) -> std::string_view;

} // namespace evc::backend::jasmin

#endif // EVC_SRC_BACKEND_JASMIN_OPCODE_HPP
