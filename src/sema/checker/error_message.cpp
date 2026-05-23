#include "sema/checker/error_message.hpp"

#include <array>
#include <cstddef>

namespace evc::sema::checker {

    namespace {

        constexpr auto kErrorMessageCount = static_cast<std::size_t>(ErrorMessage::Count);

        constexpr std::array<ErrorMessageSpec, kErrorMessageCount> kErrorMessages{
            ErrorMessageSpec{ "*0",                          "main function is missing"},
            ErrorMessageSpec{ "*1",                    "return type of main is not int"},
            ErrorMessageSpec{ "*2",                             "identifier redeclared"},
            ErrorMessageSpec{ "*3",                          "identifier declared void"},
            ErrorMessageSpec{ "*4",                        "identifier declared void[]"},
            ErrorMessageSpec{ "*5",                             "identifier undeclared"},
            ErrorMessageSpec{ "*6",                           "incompatible type for ="},
            ErrorMessageSpec{ "*7",                      "invalid lvalue in assignment"},
            ErrorMessageSpec{ "*8",                      "incompatible type for return"},
            ErrorMessageSpec{ "*9",        "incompatible type for this binary operator"},
            ErrorMessageSpec{"*10",         "incompatible type for this unary operator"},
            ErrorMessageSpec{"*11",      "attempt to use an array/function as a scalar"},
            ErrorMessageSpec{"*12",      "attempt to use a scalar/function as an array"},
            ErrorMessageSpec{"*13",       "wrong type for element in array initialiser"},
            ErrorMessageSpec{"*14", "invalid initialiser: array initialiser for scalar"},
            ErrorMessageSpec{"*15", "invalid initialiser: scalar initialiser for array"},
            ErrorMessageSpec{"*16",              "excess elements in array initialiser"},
            ErrorMessageSpec{"*17",                 "array subscript is not an integer"},
            ErrorMessageSpec{"*18",                                "array size missing"},
            ErrorMessageSpec{"*19", "attempt to reference a scalar/array as a function"},
            ErrorMessageSpec{"*20",                     "if conditional is not boolean"},
            ErrorMessageSpec{"*21",                    "for conditional is not boolean"},
            ErrorMessageSpec{"*22",                  "while conditional is not boolean"},
            ErrorMessageSpec{"*23",                      "break must be in a while/for"},
            ErrorMessageSpec{"*24",                   "continue must be in a while/for"},
            ErrorMessageSpec{"*25",                        "too many actual parameters"},
            ErrorMessageSpec{"*26",                         "too few actual parameters"},
            ErrorMessageSpec{"*27",                   "wrong type for actual parameter"},
            ErrorMessageSpec{"*28",                                            "misc 1"},
            ErrorMessageSpec{"*29",                                            "misc 2"},
            ErrorMessageSpec{"*30",                          "statement(s) not reached"},
            ErrorMessageSpec{"*31",                          "missing return statement"},
        };

        static_assert(kErrorMessages.size() == kErrorMessageCount);

    } // namespace

    auto errorMessageSpec(ErrorMessage error) -> ErrorMessageSpec {
        auto const index = static_cast<std::size_t>(error);
        if (index < kErrorMessages.size()) {
            return kErrorMessages[index];
        }
        return kErrorMessages[static_cast<std::size_t>(ErrorMessage::Misc1)];
    }

} // namespace evc::sema::checker
