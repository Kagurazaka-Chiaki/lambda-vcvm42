#include "backend/jasmin/jasmin_backend.hpp"

#include <sstream>

#include "backend/jasmin/class_emitter.hpp"
#include "backend/jasmin/descriptor.hpp"
#include "backend/jasmin/jasmin_writer.hpp"
#include "backend/jasmin/jvm.hpp"
#include "backend/jasmin/method_emitter.hpp"

namespace evc::backend::jasmin {

    auto JasminBackend::emit(ir::nodes::Module const &module) const -> std::string {
        std::ostringstream output;
        JasminWriter       writer{output};
        writer.line(jvm::kClass, ' ', jvm::kPublicModifier, ' ', module.name);
        writer.line(jvm::kSuper, ' ', jvm::kObjectClass);
        writer.blank();

        for (auto const &global: module.globals) {
            writer.line(jvm::kStaticField, ' ', global.name, ' ', descriptor(global.type));
        }
        if (!module.globals.empty()) {
            writer.blank();
        }

        emitClassInitializer(module, output);
        emitConstructor(output);

        for (auto const &function: module.functions) {
            MethodEmitter{module, function, output}.emit();
        }

        return output.str();
    }

} // namespace evc::backend::jasmin
