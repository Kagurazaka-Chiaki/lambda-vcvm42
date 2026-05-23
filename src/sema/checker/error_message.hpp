#ifndef EVC_SRC_SEMA_CHECKER_ERROR_MESSAGE_HPP
#define EVC_SRC_SEMA_CHECKER_ERROR_MESSAGE_HPP

#include <string_view>

namespace evc::sema::checker {

    enum class ErrorMessage {
        MissingMain,
        MainReturnTypeNotInt,
        IdentifierRedeclared,
        IdentifierDeclaredVoid,
        IdentifierDeclaredVoidArray,
        IdentifierUndeclared,
        IncompatibleTypeForAssignment,
        InvalidLvalueInAssignment,
        IncompatibleTypeForReturn,
        IncompatibleTypeForBinaryOperator,
        IncompatibleTypeForUnaryOperator,
        ArrayFunctionAsScalar,
        ScalarFunctionAsArray,
        WrongTypeForArrayInitialiser,
        InvalidInitialiserArrayForScalar,
        InvalidInitialiserScalarForArray,
        ExcessElementsInArrayInitialiser,
        ArraySubscriptNotInteger,
        ArraySizeMissing,
        ScalarArrayAsFunction,
        IfConditionalNotBoolean,
        ForConditionalNotBoolean,
        WhileConditionalNotBoolean,
        BreakNotInLoop,
        ContinueNotInLoop,
        TooManyActualParameters,
        TooFewActualParameters,
        WrongTypeForActualParameter,
        Misc1,
        Misc2,
        StatementsNotReached,
        MissingReturnStatement,
        Count,
    };

    struct ErrorMessageSpec {
        std::string_view code;
        std::string_view message;
    };

    [[nodiscard]] auto errorMessageSpec(ErrorMessage error) -> ErrorMessageSpec;

} // namespace evc::sema::checker

#endif // EVC_SRC_SEMA_CHECKER_ERROR_MESSAGE_HPP
