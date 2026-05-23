#include <optional>
#include <string>
#include <utility>

#include "ir/builder/module_builder_internal.hpp"

namespace evc::ir::builder::detail {

    using evc::ir::nodes::Value;
    using evc::ir::nodes::valueTypeName;

    namespace {

        class TypeConverter final : public AstVisitor {
          public:
            [[nodiscard]] static auto convert(TypeNode const &type) -> Type {
                TypeConverter converter;
                type.accept(converter);
                return converter.result_;
            }

            void visitPrimitiveType(PrimitiveType const &type) override {
                switch (type.kind) {
                    case PrimitiveTypeKind::Int:
                        result_ = primitiveIrType(ValueType::Int);
                        return;
                    case PrimitiveTypeKind::Float:
                        result_ = primitiveIrType(ValueType::Float);
                        return;
                    case PrimitiveTypeKind::Boolean:
                        result_ = primitiveIrType(ValueType::Boolean);
                        return;
                    case PrimitiveTypeKind::Void:
                        result_ = primitiveIrType(ValueType::Void);
                        return;
                    case PrimitiveTypeKind::String:
                        result_ = primitiveIrType(ValueType::String);
                        return;
                    case PrimitiveTypeKind::Error:
                        result_ = primitiveIrType(ValueType::Error);
                        return;
                }
                result_ = primitiveIrType(ValueType::Error);
            }

            void visitPointerType(PointerType const &type) override {
                auto const pointee = convert(*type.pointee);
                result_            = {
                    .kind       = ValueType::Pointer,
                    .element    = std::string{valueTypeName(pointee.kind)},
                    .array_size = std::nullopt,
                };
            }

            void visitArrayType(ArrayType const &type) override {
                auto const element = convert(*type.element_type);
                result_            = {
                    .kind       = ValueType::Array,
                    .element    = std::string{valueTypeName(element.kind)},
                    .array_size = type.size,
                };
            }

          private:
            Type result_{primitiveIrType(ValueType::Error)};
        };

    } // namespace

    auto primitiveIrType(ValueType kind) -> Type {
        return Type{.kind = kind, .element = {}, .array_size = std::nullopt};
    }

    auto literalIrType(LiteralKind kind) -> Type {
        switch (kind) {
            case LiteralKind::Int:
                return primitiveIrType(ValueType::Int);
            case LiteralKind::Float:
                return primitiveIrType(ValueType::Float);
            case LiteralKind::Boolean:
                return primitiveIrType(ValueType::Boolean);
            case LiteralKind::String:
                return primitiveIrType(ValueType::String);
            case LiteralKind::Unknown:
                return primitiveIrType(ValueType::Error);
        }
        return primitiveIrType(ValueType::Error);
    }

    auto sameType(Type const &left, Type const &right) -> bool {
        return left.kind == right.kind && left.element == right.element && left.array_size == right.array_size;
    }

    auto isNumeric(Type const &type) -> bool {
        return type.kind == ValueType::Int || type.kind == ValueType::Float;
    }

    auto shouldCoerceIntToFloat(Type const &from, Type const &to) -> bool {
        return from.kind == ValueType::Int && to.kind == ValueType::Float;
    }

    auto irInstruction(
        InstructionKind          kind,
        std::string              result,
        std::string              op,
        Type                     type,
        std::vector<std::string> operands
    ) -> Instruction {
        return Instruction{
            .kind     = kind,
            .result   = std::move(result),
            .op       = std::move(op),
            .type     = std::move(type),
            .operands = std::move(operands),
        };
    }

    auto convertType(TypeNode const &type) -> Type {
        return TypeConverter::convert(type);
    }

    auto Builder::typeForValue(std::string const &value) const -> Type {
        if (auto const iterator = value_types_.find(value); iterator != value_types_.end()) { return iterator->second; }
        return primitiveIrType(ValueType::Error);
    }

    auto Builder::typeForName(std::string const &name) const -> Type {
        if (auto const iterator = local_types_.find(name); iterator != local_types_.end()) { return iterator->second; }
        if (auto const iterator = global_types_.find(name); iterator != global_types_.end()) {
            return iterator->second;
        }
        return primitiveIrType(ValueType::Error);
    }

    auto Builder::unaryResultType(std::string const &op, Type const &operand) const -> Type {
        if (op == "!" || op == "*") {
            return op == "!" ? primitiveIrType(ValueType::Boolean) : arrayElementType(operand);
        }
        if (op == "&") {
            return Type{
                .kind       = ValueType::Pointer,
                .element    = std::string{valueTypeName(operand.kind)},
                .array_size = std::nullopt
            };
        }
        return operand;
    }

    auto Builder::binaryResultType(std::string const &op, Type const &left, Type const &right) const -> Type {
        if (op == "&&" || op == "||" || op == "==" || op == "!=" || op == "<" || op == "<=" || op == ">" ||
            op == ">=") {
            return primitiveIrType(ValueType::Boolean);
        }
        if (isNumeric(left) && isNumeric(right)) {
            return left.kind == ValueType::Float || right.kind == ValueType::Float ? primitiveIrType(ValueType::Float)
                                                                                   : primitiveIrType(ValueType::Int);
        }
        if (sameType(left, right)) { return left; }
        return primitiveIrType(ValueType::Error);
    }

    auto Builder::shouldUseFloatOperands(std::string const &op, Type const &left, Type const &right) const -> bool {
        if (!isNumeric(left) || !isNumeric(right)) { return false; }
        if (left.kind != ValueType::Float && right.kind != ValueType::Float) { return false; }
        return op == "+" || op == "-" || op == "*" || op == "/" || op == "==" || op == "!=" || op == "<" ||
               op == "<=" || op == ">" || op == ">=";
    }

    auto Builder::arrayElementType(Type const &array_type) const -> Type {
        if (array_type.kind != ValueType::Array && array_type.kind != ValueType::Pointer) {
            return primitiveIrType(ValueType::Error);
        }
        if (array_type.element == "float") { return primitiveIrType(ValueType::Float); }
        if (array_type.element == "boolean") { return primitiveIrType(ValueType::Boolean); }
        if (array_type.element == "string") { return primitiveIrType(ValueType::String); }
        return primitiveIrType(ValueType::Int);
    }

    void Builder::coerceCurrentValue(Type const &expected) {
        if (!shouldCoerceIntToFloat(current_type_, expected)) { return; }

        auto const result = temp();
        auto const type   = primitiveIrType(ValueType::Float);
        emit(irInstruction(InstructionKind::IntToFloat, result, {}, type, {current_value_}));
        bindValue(result, type);
    }

} // namespace evc::ir::builder::detail
