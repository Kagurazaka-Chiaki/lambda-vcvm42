#include "vm/runtime/runtime.hpp"

namespace evc::vm::runtime {

    auto Runtime::name() noexcept -> std::string_view {
        return "evc-vm";
    }

} // namespace evc::vm::runtime
