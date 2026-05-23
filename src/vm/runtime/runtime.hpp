#ifndef EVC_SRC_VM_RUNTIME_RUNTIME_HPP
#define EVC_SRC_VM_RUNTIME_RUNTIME_HPP

#include <string_view>

namespace evc::vm::runtime {

    class Runtime {
      public:
        [[nodiscard]] static auto name() noexcept -> std::string_view;
    };

} // namespace evc::vm::runtime

#endif // EVC_SRC_VM_RUNTIME_RUNTIME_HPP
