#include "backend/jasmin/opcode.hpp"

#include "backend/jasmin/jvm.hpp"

namespace evc::backend::jasmin {

    namespace {

        using evc::ir::nodes::Type;
        using evc::ir::nodes::ValueType;

        [[nodiscard]] auto isReferenceType(Type const &type) -> bool {
            return type.kind == ValueType::Array || type.kind == ValueType::String;
        }

    } // namespace

    auto loadOpcode(Type const &type) -> std::string_view {
        if (type.kind == ValueType::Float) {
            return jvm::kFLoad;
        }
        if (isReferenceType(type)) {
            return jvm::kALoad;
        }
        return jvm::kILoad;
    }

    auto storeOpcode(Type const &type) -> std::string_view {
        if (type.kind == ValueType::Float) {
            return jvm::kFStore;
        }
        if (isReferenceType(type)) {
            return jvm::kAStore;
        }
        return jvm::kIStore;
    }

    auto indexedLoadOpcode(Type const &type, int slot) -> std::string_view {
        if (type.kind == ValueType::Float) {
            switch (slot) {
                case 0:
                    return jvm::kFLoad0;
                case 1:
                    return jvm::kFLoad1;
                case 2:
                    return jvm::kFLoad2;
                case 3:
                    return jvm::kFLoad3;
                default:
                    return {};
            }
        }

        if (isReferenceType(type)) {
            switch (slot) {
                case 0:
                    return jvm::kALoad0;
                case 1:
                    return jvm::kALoad1;
                case 2:
                    return jvm::kALoad2;
                case 3:
                    return jvm::kALoad3;
                default:
                    return {};
            }
        }

        switch (slot) {
            case 0:
                return jvm::kILoad0;
            case 1:
                return jvm::kILoad1;
            case 2:
                return jvm::kILoad2;
            case 3:
                return jvm::kILoad3;
            default:
                return {};
        }
    }

    auto indexedStoreOpcode(Type const &type, int slot) -> std::string_view {
        if (type.kind == ValueType::Float) {
            switch (slot) {
                case 0:
                    return jvm::kFStore0;
                case 1:
                    return jvm::kFStore1;
                case 2:
                    return jvm::kFStore2;
                case 3:
                    return jvm::kFStore3;
                default:
                    return {};
            }
        }

        if (isReferenceType(type)) {
            switch (slot) {
                case 0:
                    return jvm::kAStore0;
                case 1:
                    return jvm::kAStore1;
                case 2:
                    return jvm::kAStore2;
                case 3:
                    return jvm::kAStore3;
                default:
                    return {};
            }
        }

        switch (slot) {
            case 0:
                return jvm::kIStore0;
            case 1:
                return jvm::kIStore1;
            case 2:
                return jvm::kIStore2;
            case 3:
                return jvm::kIStore3;
            default:
                return {};
        }
    }

    auto arrayLoadOpcode(Type const &element_type) -> std::string_view {
        if (element_type.kind == ValueType::Float) {
            return jvm::kFALoad;
        }
        if (element_type.kind == ValueType::Boolean) {
            return jvm::kBALoad;
        }
        return jvm::kIALoad;
    }

    auto arrayStoreOpcode(Type const &element_type) -> std::string_view {
        if (element_type.kind == ValueType::Float) {
            return jvm::kFAStore;
        }
        if (element_type.kind == ValueType::Boolean) {
            return jvm::kBAStore;
        }
        return jvm::kIAStore;
    }

    auto returnOpcode(Type const &type) -> std::string_view {
        if (type.kind == ValueType::Void) {
            return jvm::kReturn;
        }
        if (type.kind == ValueType::Float) {
            return jvm::kFReturn;
        }
        if (type.kind == ValueType::Array) {
            return jvm::kAReturn;
        }
        return jvm::kIReturn;
    }

    auto compareOpcode(std::string_view op) -> std::string_view {
        if (op == "==") {
            return jvm::kIfICmpEq;
        }
        if (op == "!=") {
            return jvm::kIfICmpNe;
        }
        if (op == "<") {
            return jvm::kIfICmpLt;
        }
        if (op == "<=") {
            return jvm::kIfICmpLe;
        }
        if (op == ">") {
            return jvm::kIfICmpGt;
        }
        if (op == ">=") {
            return jvm::kIfICmpGe;
        }
        return {};
    }

    auto floatCompareOpcode(std::string_view op) -> std::string_view {
        if (op == "==") {
            return jvm::kIfEq;
        }
        if (op == "!=") {
            return jvm::kIfNe;
        }
        if (op == "<") {
            return jvm::kIfLt;
        }
        if (op == "<=") {
            return jvm::kIfLe;
        }
        if (op == ">") {
            return jvm::kIfGt;
        }
        if (op == ">=") {
            return jvm::kIfGe;
        }
        return {};
    }

} // namespace evc::backend::jasmin
