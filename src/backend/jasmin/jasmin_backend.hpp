#ifndef EVC_SRC_BACKEND_JASMIN_JASMIN_BACKEND_HPP
#define EVC_SRC_BACKEND_JASMIN_JASMIN_BACKEND_HPP

#include <string>

#include "ir/nodes/module.hpp"

namespace evc::backend::jasmin {

    class JasminBackend {
      public:
        [[nodiscard]] auto emit(ir::nodes::Module const &module) const -> std::string;
    };

} // namespace evc::backend::jasmin

#endif // EVC_SRC_BACKEND_JASMIN_JASMIN_BACKEND_HPP
