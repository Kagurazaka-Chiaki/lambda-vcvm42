#include "sema/checker/standard_environment.hpp"

#include <array>

namespace evc::sema::checker {

    namespace {

        using evc::sema::types::TypeKind;

        constexpr std::array<StandardParameterSpec, 1> kIntParameter{
            StandardParameterSpec{.name = "x", .type = TypeKind::Int},
        };

        constexpr std::array<StandardParameterSpec, 1> kFloatParameter{
            StandardParameterSpec{.name = "x", .type = TypeKind::Float},
        };

        constexpr std::array<StandardParameterSpec, 1> kBooleanParameter{
            StandardParameterSpec{.name = "x", .type = TypeKind::Boolean},
        };

        constexpr std::array<StandardParameterSpec, 1> kStringParameter{
            StandardParameterSpec{.name = "x", .type = TypeKind::String},
        };

        constexpr std::array<StandardFunctionSpec, 11> kStandardFunctions{
            StandardFunctionSpec{     .name = "getInt",   .return_type = TypeKind::Int,                .parameters = {}},
            StandardFunctionSpec{     .name = "putInt",  .return_type = TypeKind::Void,     .parameters = kIntParameter},
            StandardFunctionSpec{   .name = "putIntLn",  .return_type = TypeKind::Void,     .parameters = kIntParameter},
            StandardFunctionSpec{   .name = "getFloat", .return_type = TypeKind::Float,                .parameters = {}},
            StandardFunctionSpec{   .name = "putFloat",  .return_type = TypeKind::Void,   .parameters = kFloatParameter},
            StandardFunctionSpec{ .name = "putFloatLn",  .return_type = TypeKind::Void,   .parameters = kFloatParameter},
            StandardFunctionSpec{    .name = "putBool",  .return_type = TypeKind::Void, .parameters = kBooleanParameter},
            StandardFunctionSpec{  .name = "putBoolLn",  .return_type = TypeKind::Void, .parameters = kBooleanParameter},
            StandardFunctionSpec{  .name = "putString",  .return_type = TypeKind::Void,  .parameters = kStringParameter},
            StandardFunctionSpec{.name = "putStringLn",  .return_type = TypeKind::Void,  .parameters = kStringParameter},
            StandardFunctionSpec{      .name = "putLn",  .return_type = TypeKind::Void,                .parameters = {}},
        };

    } // namespace

    auto standardEnvironmentFunctions() -> std::span<StandardFunctionSpec const> {
        return kStandardFunctions;
    }

} // namespace evc::sema::checker
