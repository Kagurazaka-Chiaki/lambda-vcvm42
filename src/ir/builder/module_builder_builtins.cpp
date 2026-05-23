#include "ir/builder/module_builder_internal.hpp"

namespace evc::ir::builder::detail {

    auto Builder::typeForFunction(std::string const &name) const -> Type {
        if (auto const iterator = function_return_types_.find(name); iterator != function_return_types_.end()) {
            return iterator->second;
        }
        if (name == "getInt") { return primitiveIrType(ValueType::Int); }
        if (name == "getFloat") { return primitiveIrType(ValueType::Float); }
        if (name == "putInt" || name == "putIntLn" || name == "putBool" || name == "putBoolLn" || name == "putFloat" ||
            name == "putFloatLn" || name == "putString" || name == "putStringLn" || name == "putLn") {
            return primitiveIrType(ValueType::Void);
        }
        return primitiveIrType(ValueType::Error);
    }

    auto Builder::isBuiltinFunction(std::string const &name) const -> bool {
        return name == "getInt" || name == "getFloat" || name == "putInt" || name == "putIntLn" || name == "putBool" ||
               name == "putBoolLn" || name == "putFloat" || name == "putFloatLn" || name == "putString" ||
               name == "putStringLn" || name == "putLn";
    }

    auto Builder::functionParameterTypes(std::string const &name) const -> std::vector<Type> {
        if (auto const iterator = function_parameter_types_.find(name); iterator != function_parameter_types_.end()) {
            return iterator->second;
        }
        if (name == "putFloat" || name == "putFloatLn") { return {primitiveIrType(ValueType::Float)}; }
        if (name == "putInt" || name == "putIntLn") { return {primitiveIrType(ValueType::Int)}; }
        if (name == "putBool" || name == "putBoolLn") { return {primitiveIrType(ValueType::Boolean)}; }
        if (name == "putString" || name == "putStringLn") { return {primitiveIrType(ValueType::String)}; }
        return {};
    }

} // namespace evc::ir::builder::detail
