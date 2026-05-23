#ifndef EVC_SRC_BACKEND_JASMIN_RUNTIME_ABI_HPP
#define EVC_SRC_BACKEND_JASMIN_RUNTIME_ABI_HPP

#include <string_view>

namespace evc::backend::jasmin::runtime_abi {

    inline constexpr std::string_view kRuntimeClass = "EVC/lang/System";

    inline constexpr std::string_view kGetIntName      = "getInt";
    inline constexpr std::string_view kGetFloatName    = "getFloat";
    inline constexpr std::string_view kPutIntName      = "putInt";
    inline constexpr std::string_view kPutIntLnName    = "putIntLn";
    inline constexpr std::string_view kPutBoolName     = "putBool";
    inline constexpr std::string_view kPutBoolLnName   = "putBoolLn";
    inline constexpr std::string_view kPutFloatName    = "putFloat";
    inline constexpr std::string_view kPutFloatLnName  = "putFloatLn";
    inline constexpr std::string_view kPutStringName   = "putString";
    inline constexpr std::string_view kPutStringLnName = "putStringLn";
    inline constexpr std::string_view kPutLnName       = "putLn";

    inline constexpr std::string_view kGetIntDescriptor    = "()I";
    inline constexpr std::string_view kGetFloatDescriptor  = "()F";
    inline constexpr std::string_view kPutIntDescriptor    = "(I)V";
    inline constexpr std::string_view kPutBoolDescriptor   = "(Z)V";
    inline constexpr std::string_view kPutFloatDescriptor  = "(F)V";
    inline constexpr std::string_view kPutStringDescriptor = "(Ljava/lang/String;)V";
    inline constexpr std::string_view kPutLnDescriptor     = "()V";

    [[nodiscard]] inline auto runtimeMethodDescriptor(std::string_view name) -> std::string_view {
        if (name == kGetIntName) {
            return kGetIntDescriptor;
        }
        if (name == kGetFloatName) {
            return kGetFloatDescriptor;
        }
        if (name == kPutIntName || name == kPutIntLnName) {
            return kPutIntDescriptor;
        }
        if (name == kPutBoolName || name == kPutBoolLnName) {
            return kPutBoolDescriptor;
        }
        if (name == kPutFloatName || name == kPutFloatLnName) {
            return kPutFloatDescriptor;
        }
        if (name == kPutStringName || name == kPutStringLnName) {
            return kPutStringDescriptor;
        }
        if (name == kPutLnName) {
            return kPutLnDescriptor;
        }
        return {};
    }

} // namespace evc::backend::jasmin::runtime_abi

#endif // EVC_SRC_BACKEND_JASMIN_RUNTIME_ABI_HPP
