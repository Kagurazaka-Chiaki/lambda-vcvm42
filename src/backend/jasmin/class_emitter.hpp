#ifndef EVC_SRC_BACKEND_JASMIN_CLASS_EMITTER_HPP
#define EVC_SRC_BACKEND_JASMIN_CLASS_EMITTER_HPP

#include <sstream>

#include "ir/nodes/module.hpp"

namespace evc::backend::jasmin {

    void emitClassInitializer(ir::nodes::Module const &module, std::ostringstream &output);
    void emitConstructor(std::ostringstream &output);

} // namespace evc::backend::jasmin

#endif // EVC_SRC_BACKEND_JASMIN_CLASS_EMITTER_HPP
