#include "backend/jasmin/descriptor.hpp"

#include "backend/jasmin/jvm.hpp"

namespace evc::backend::jasmin {

    using evc::ir::nodes::Function;
    using evc::ir::nodes::Type;
    using evc::ir::nodes::ValueType;

    auto descriptor(Type const &type) -> std::string {
        switch (type.kind) {
            case ValueType::Int:
                return std::string{jvm::kIntDescriptor};
            case ValueType::Boolean:
                return std::string{jvm::kBooleanDescriptor};
            case ValueType::Float:
                return std::string{jvm::kFloatDescriptor};
            case ValueType::Void:
                return std::string{jvm::kVoidDescriptor};
            case ValueType::String:
                return std::string{jvm::kStringDescriptor};
            case ValueType::Pointer:
                return std::string{jvm::kIntDescriptor};
            case ValueType::Array:
                if (type.element == "float") {
                    return jvm::arrayDescriptor(jvm::kFloatDescriptor);
                }
                if (type.element == "boolean") {
                    return jvm::arrayDescriptor(jvm::kBooleanDescriptor);
                }
                return jvm::arrayDescriptor(jvm::kIntDescriptor);
            case ValueType::Error:
                return std::string{jvm::kVoidDescriptor};
        }
        return std::string{jvm::kVoidDescriptor};
    }

    auto methodDescriptor(Function const &function) -> std::string {
        std::string parameter_descriptors;
        for (auto const &parameter: function.parameters) {
            parameter_descriptors += descriptor(parameter.type);
        }
        return jvm::methodDescriptor(parameter_descriptors, descriptor(function.return_type));
    }

    auto arrayElementName(Type const &type) -> std::string_view {
        if (type.element == "float") {
            return jvm::kNewArrayFloat;
        }
        if (type.element == "boolean") {
            return jvm::kNewArrayBoolean;
        }
        return jvm::kNewArrayInt;
    }

} // namespace evc::backend::jasmin
