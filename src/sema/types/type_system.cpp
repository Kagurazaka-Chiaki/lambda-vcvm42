#include "sema/types/type_system.hpp"

#include <utility>

namespace evc::sema::types {

    auto Type::is(TypeKind expected) const -> bool {
        return kind == expected;
    }

    auto Type::isNumeric() const -> bool {
        return kind == TypeKind::Int || kind == TypeKind::Float;
    }

    auto Type::isScalar() const -> bool {
        return kind == TypeKind::Int || kind == TypeKind::Float ||
               kind == TypeKind::Boolean || kind == TypeKind::String ||
               kind == TypeKind::Pointer;
    }

    auto Type::equals(Type const &other) const -> bool {
        if (kind != other.kind) {
            return false;
        }
        if (kind == TypeKind::Pointer || kind == TypeKind::Array) {
            if (element == nullptr || other.element == nullptr) {
                return element == other.element;
            }
            return element->equals(*other.element);
        }
        return true;
    }

    auto Type::assignableFrom(Type const &source) const -> bool {
        if (kind == TypeKind::Error || source.kind == TypeKind::Error) {
            return true;
        }
        if (equals(source)) {
            return true;
        }
        return kind == TypeKind::Float && source.kind == TypeKind::Int;
    }

    auto Type::elementType() const -> Type {
        if (element == nullptr) {
            return TypeSystem::primitive(TypeKind::Error);
        }
        return *element;
    }

    auto Type::name() const -> std::string {
        switch (kind) {
            case TypeKind::Int:
                return "int";
            case TypeKind::Float:
                return "float";
            case TypeKind::Boolean:
                return "boolean";
            case TypeKind::Void:
                return "void";
            case TypeKind::String:
                return "string";
            case TypeKind::Error:
                return "error";
            case TypeKind::Pointer:
                return elementType().name() + "*";
            case TypeKind::Array:
                return elementType().name() + "[]";
        }
        return "error";
    }

    auto TypeSystem::isBuiltin(std::string_view name) -> bool {
        return name == "int" || name == "float" || name == "boolean" || name == "void" ||
               name == "string";
    }

    auto TypeSystem::primitive(TypeKind kind) -> Type {
        return Type{.kind = kind, .element = nullptr, .array_size = std::nullopt};
    }

    auto TypeSystem::pointerTo(Type pointee) -> Type {
        return Type{.kind = TypeKind::Pointer, .element = std::make_shared<Type>(std::move(pointee)), .array_size = std::nullopt};
    }

    auto TypeSystem::arrayOf(Type element, std::optional<std::size_t> size) -> Type {
        return Type{.kind = TypeKind::Array, .element = std::make_shared<Type>(std::move(element)), .array_size = size};
    }

    auto TypeSystem::fromAst(frontend::ast::TypeNode const &type) -> Type {
        using namespace frontend::ast;

        if (auto const *primitive_type = dynamic_cast<PrimitiveType const *>(&type)) {
            switch (primitive_type->kind) {
                case PrimitiveTypeKind::Int:
                    return primitive(TypeKind::Int);
                case PrimitiveTypeKind::Float:
                    return primitive(TypeKind::Float);
                case PrimitiveTypeKind::Boolean:
                    return primitive(TypeKind::Boolean);
                case PrimitiveTypeKind::Void:
                    return primitive(TypeKind::Void);
                case PrimitiveTypeKind::String:
                    return primitive(TypeKind::String);
                case PrimitiveTypeKind::Error:
                    return primitive(TypeKind::Error);
            }
        }

        if (auto const *pointer_type = dynamic_cast<PointerType const *>(&type)) {
            return pointerTo(fromAst(*pointer_type->pointee));
        }

        if (auto const *array_type = dynamic_cast<ArrayType const *>(&type)) {
            return arrayOf(fromAst(*array_type->element_type), array_type->size);
        }

        return primitive(TypeKind::Error);
    }

    auto TypeSystem::canCoerceIntToFloat(Type const &target, Type const &source) -> bool {
        return target.kind == TypeKind::Float && source.kind == TypeKind::Int;
    }

} // namespace evc::sema::types
