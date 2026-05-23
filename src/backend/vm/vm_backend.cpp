#include "backend/vm/vm_backend.hpp"

namespace evc::backend::vm {

    auto VmBackend::emit(ir::nodes::Module const &module) const -> std::string {
        return "module " + module.name + "\n";
    }

} // namespace evc::backend::vm
