#ifndef EVC_SRC_SEMA_CHECKER_STANDARD_ENVIRONMENT_HPP
#define EVC_SRC_SEMA_CHECKER_STANDARD_ENVIRONMENT_HPP

#include <span>
#include <string_view>

#include "sema/types/type_system.hpp"

namespace evc::sema::checker {

    struct StandardParameterSpec {
        std::string_view           name;
        evc::sema::types::TypeKind type;
    };

    struct StandardFunctionSpec {
        std::string_view                       name;
        evc::sema::types::TypeKind             return_type;
        std::span<StandardParameterSpec const> parameters;
    };

    [[nodiscard]] auto standardEnvironmentFunctions() -> std::span<StandardFunctionSpec const>;

} // namespace evc::sema::checker

#endif // EVC_SRC_SEMA_CHECKER_STANDARD_ENVIRONMENT_HPP
