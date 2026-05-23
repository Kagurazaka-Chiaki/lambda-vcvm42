#ifndef EVC_SRC_SEMA_TYPES_TYPE_SYSTEM_HPP
#define EVC_SRC_SEMA_TYPES_TYPE_SYSTEM_HPP

#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include "frontend/ast/nodes.hpp"

namespace evc::sema::types {

    enum class TypeKind {
        Int,
        Float,
        Boolean,
        Void,
        String,
        Error,
        Pointer,
        Array,
    };

    struct Type {
        TypeKind                    kind = TypeKind::Error;
        std::shared_ptr<Type const> element;
        std::optional<std::size_t>  array_size;

        [[nodiscard]] auto is(TypeKind expected) const -> bool;
        [[nodiscard]] auto isNumeric() const -> bool;
        [[nodiscard]] auto isScalar() const -> bool;
        [[nodiscard]] auto equals(Type const &other) const -> bool;
        [[nodiscard]] auto assignableFrom(Type const &source) const -> bool;
        [[nodiscard]] auto elementType() const -> Type;
        [[nodiscard]] auto name() const -> std::string;
    };

    class TypeSystem {
      public:
        [[nodiscard]] static auto isBuiltin(std::string_view name) -> bool;
        [[nodiscard]] static auto primitive(TypeKind kind) -> Type;
        [[nodiscard]] static auto pointerTo(Type pointee) -> Type;
        [[nodiscard]] static auto arrayOf(Type element, std::optional<std::size_t> size) -> Type;
        [[nodiscard]] static auto fromAst(frontend::ast::TypeNode const &type) -> Type;
        [[nodiscard]] static auto canCoerceIntToFloat(Type const &target, Type const &source)
            -> bool;
    };

} // namespace evc::sema::types

#endif // EVC_SRC_SEMA_TYPES_TYPE_SYSTEM_HPP
