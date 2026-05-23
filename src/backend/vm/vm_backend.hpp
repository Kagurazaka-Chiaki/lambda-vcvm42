#ifndef EVC_SRC_BACKEND_VM_VM_BACKEND_HPP
#define EVC_SRC_BACKEND_VM_VM_BACKEND_HPP

#include <string>

#include "ir/nodes/module.hpp"

namespace evc::backend::vm {

    class VmBackend {
      public:
        [[nodiscard]] auto emit(ir::nodes::Module const &module) const -> std::string;
    };

} // namespace evc::backend::vm

#endif // EVC_SRC_BACKEND_VM_VM_BACKEND_HPP
