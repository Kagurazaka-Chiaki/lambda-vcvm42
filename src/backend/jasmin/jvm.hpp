#ifndef EVC_SRC_BACKEND_JASMIN_JVM_HPP
#define EVC_SRC_BACKEND_JASMIN_JVM_HPP

#include <string>
#include <string_view>

namespace evc::backend::jasmin::jvm {

    inline constexpr int kMaxByte           = 255;
    inline constexpr int kMaxShort          = 65535;
    inline constexpr int kMaxLocalVarIndex  = kMaxShort;
    inline constexpr int kMaxOpStack        = kMaxShort;
    inline constexpr int kMinByteImmediate  = -128;
    inline constexpr int kMaxByteImmediate  = 127;
    inline constexpr int kMinShortImmediate = -32768;
    inline constexpr int kMaxShortImmediate = 32767;

    inline constexpr std::string_view kSource      = ".source";
    inline constexpr std::string_view kClass       = ".class";
    inline constexpr std::string_view kStaticField = ".field static";
    inline constexpr std::string_view kLimit       = ".limit";
    inline constexpr std::string_view kMethodStart = ".method";
    inline constexpr std::string_view kMethodEnd   = ".end";
    inline constexpr std::string_view kSuper       = ".super";
    inline constexpr std::string_view kVar         = ".var";
    inline constexpr std::string_view kLine        = ".line";

    inline constexpr std::string_view kIntDescriptor        = "I";
    inline constexpr std::string_view kFloatDescriptor      = "F";
    inline constexpr std::string_view kBooleanDescriptor    = "Z";
    inline constexpr std::string_view kVoidDescriptor       = "V";
    inline constexpr std::string_view kStringDescriptor     = "Ljava/lang/String;";
    inline constexpr std::string_view kArrayDescriptor      = "[";
    inline constexpr std::string_view kClassDescriptor      = "L";
    inline constexpr std::string_view kDescriptorEnd        = ";";
    inline constexpr std::string_view kParameterStart       = "(";
    inline constexpr std::string_view kParameterEnd         = ")";
    inline constexpr std::string_view kMemberSeparator      = "/";
    inline constexpr std::string_view kVoidMethodDescriptor = "()V";
    inline constexpr std::string_view kLabelPrefix          = "L";
    inline constexpr std::string_view kLabelSuffix          = ":";

    inline constexpr std::string_view kPublicModifier = "public";
    inline constexpr std::string_view kStaticModifier = "static";
    inline constexpr std::string_view kMethodEndName  = "method";
    inline constexpr std::string_view kLimitLocals    = "locals";
    inline constexpr std::string_view kLimitStack     = "stack";
    inline constexpr std::string_view kVarIs          = "is";
    inline constexpr std::string_view kVarFrom        = "from";
    inline constexpr std::string_view kVarTo          = "to";

    inline constexpr std::string_view kObjectClass          = "java/lang/Object";
    inline constexpr std::string_view kConstructorName      = "<init>";
    inline constexpr std::string_view kClassInitializerName = "<clinit>";
    inline constexpr std::string_view kMainName             = "main";
    inline constexpr std::string_view kJvmMainDescriptor    = "([Ljava/lang/String;)V";
    inline constexpr std::string_view kJvmArgvDescriptor    = "[Ljava/lang/String;";
    inline constexpr std::string_view kNewArrayInt          = "int";
    inline constexpr std::string_view kNewArrayFloat        = "float";
    inline constexpr std::string_view kNewArrayBoolean      = "boolean";

    inline constexpr std::string_view kNewArray = "newarray";
    inline constexpr std::string_view kIAStore  = "iastore";
    inline constexpr std::string_view kFAStore  = "fastore";
    inline constexpr std::string_view kBAStore  = "bastore";
    inline constexpr std::string_view kIALoad   = "iaload";
    inline constexpr std::string_view kFALoad   = "faload";
    inline constexpr std::string_view kBALoad   = "baload";

    inline constexpr std::string_view kFAdd  = "fadd";
    inline constexpr std::string_view kIAdd  = "iadd";
    inline constexpr std::string_view kFSub  = "fsub";
    inline constexpr std::string_view kISub  = "isub";
    inline constexpr std::string_view kFMul  = "fmul";
    inline constexpr std::string_view kIMul  = "imul";
    inline constexpr std::string_view kFDiv  = "fdiv";
    inline constexpr std::string_view kIDiv  = "idiv";
    inline constexpr std::string_view kFCmpG = "fcmpg";
    inline constexpr std::string_view kFCmpL = "fcmpl";
    inline constexpr std::string_view kFNeg  = "fneg";
    inline constexpr std::string_view kINeg  = "ineg";
    inline constexpr std::string_view kIXor  = "ixor";

    inline constexpr std::string_view kGetStatic = "getstatic";
    inline constexpr std::string_view kPutStatic = "putstatic";
    inline constexpr std::string_view kALoad     = "aload";
    inline constexpr std::string_view kALoad0    = "aload_0";
    inline constexpr std::string_view kALoad1    = "aload_1";
    inline constexpr std::string_view kALoad2    = "aload_2";
    inline constexpr std::string_view kALoad3    = "aload_3";
    inline constexpr std::string_view kILoad     = "iload";
    inline constexpr std::string_view kILoad0    = "iload_0";
    inline constexpr std::string_view kILoad1    = "iload_1";
    inline constexpr std::string_view kILoad2    = "iload_2";
    inline constexpr std::string_view kILoad3    = "iload_3";
    inline constexpr std::string_view kFLoad     = "fload";
    inline constexpr std::string_view kFLoad0    = "fload_0";
    inline constexpr std::string_view kFLoad1    = "fload_1";
    inline constexpr std::string_view kFLoad2    = "fload_2";
    inline constexpr std::string_view kFLoad3    = "fload_3";
    inline constexpr std::string_view kAStore    = "astore";
    inline constexpr std::string_view kAStore0   = "astore_0";
    inline constexpr std::string_view kAStore1   = "astore_1";
    inline constexpr std::string_view kAStore2   = "astore_2";
    inline constexpr std::string_view kAStore3   = "astore_3";
    inline constexpr std::string_view kFStore    = "fstore";
    inline constexpr std::string_view kFStore0   = "fstore_0";
    inline constexpr std::string_view kFStore1   = "fstore_1";
    inline constexpr std::string_view kFStore2   = "fstore_2";
    inline constexpr std::string_view kFStore3   = "fstore_3";
    inline constexpr std::string_view kIStore    = "istore";
    inline constexpr std::string_view kIStore0   = "istore_0";
    inline constexpr std::string_view kIStore1   = "istore_1";
    inline constexpr std::string_view kIStore2   = "istore_2";
    inline constexpr std::string_view kIStore3   = "istore_3";

    inline constexpr std::string_view kIConst     = "iconst";
    inline constexpr std::string_view kIConstM1   = "iconst_m1";
    inline constexpr std::string_view kIConst0    = "iconst_0";
    inline constexpr std::string_view kIConst1    = "iconst_1";
    inline constexpr std::string_view kIConst2    = "iconst_2";
    inline constexpr std::string_view kIConst3    = "iconst_3";
    inline constexpr std::string_view kIConst4    = "iconst_4";
    inline constexpr std::string_view kIConst5    = "iconst_5";
    inline constexpr std::string_view kFConst0    = "fconst_0";
    inline constexpr std::string_view kFConst1    = "fconst_1";
    inline constexpr std::string_view kFConst2    = "fconst_2";
    inline constexpr std::string_view kAConstNull = "aconst_null";
    inline constexpr std::string_view kBIPush     = "bipush";
    inline constexpr std::string_view kSIPush     = "sipush";
    inline constexpr std::string_view kLdc        = "ldc";

    inline constexpr std::string_view kInvokeStatic     = "invokestatic";
    inline constexpr std::string_view kInvokeSpecial    = "invokespecial";
    inline constexpr std::string_view kInvokeVirtual    = "invokevirtual";
    inline constexpr std::string_view kInvokeNonVirtual = "invokenonvirtual";
    inline constexpr std::string_view kFReturn          = "freturn";
    inline constexpr std::string_view kIReturn          = "ireturn";
    inline constexpr std::string_view kAReturn          = "areturn";
    inline constexpr std::string_view kReturn           = "return";

    inline constexpr std::string_view kGoto     = "goto";
    inline constexpr std::string_view kIfEq     = "ifeq";
    inline constexpr std::string_view kIfNe     = "ifne";
    inline constexpr std::string_view kIfLe     = "ifle";
    inline constexpr std::string_view kIfLt     = "iflt";
    inline constexpr std::string_view kIfGe     = "ifge";
    inline constexpr std::string_view kIfGt     = "ifgt";
    inline constexpr std::string_view kIfICmpEq = "if_icmpeq";
    inline constexpr std::string_view kIfICmpNe = "if_icmpne";
    inline constexpr std::string_view kIfICmpLe = "if_icmple";
    inline constexpr std::string_view kIfICmpLt = "if_icmplt";
    inline constexpr std::string_view kIfICmpGe = "if_icmpge";
    inline constexpr std::string_view kIfICmpGt = "if_icmpgt";

    inline constexpr std::string_view kI2F = "i2f";

    inline constexpr std::string_view kNew = "new";

    inline constexpr std::string_view kDupX2 = "dup_x2";
    inline constexpr std::string_view kDup   = "dup";
    inline constexpr std::string_view kPop   = "pop";
    inline constexpr std::string_view kNop   = "nop";

    [[nodiscard]] inline auto methodSignature(std::string_view name, std::string_view descriptor) -> std::string {
        return std::string{name} + std::string{descriptor};
    }

    [[nodiscard]] inline auto methodDescriptor(std::string_view parameter_descriptors, std::string_view return_descriptor) -> std::string {
        return std::string{kParameterStart} + std::string{parameter_descriptors} + std::string{kParameterEnd} + std::string{return_descriptor};
    }

    [[nodiscard]] inline auto arrayDescriptor(std::string_view element_descriptor) -> std::string {
        return std::string{kArrayDescriptor} + std::string{element_descriptor};
    }

    [[nodiscard]] inline auto classDescriptor(std::string_view class_name) -> std::string {
        return std::string{kClassDescriptor} + std::string{class_name} + std::string{kDescriptorEnd};
    }

    [[nodiscard]] inline auto memberReference(std::string_view owner, std::string_view member) -> std::string {
        return std::string{owner} + std::string{kMemberSeparator} + std::string{member};
    }

    [[nodiscard]] inline auto constructorReference(std::string_view owner) -> std::string {
        return memberReference(owner, methodSignature(kConstructorName, kVoidMethodDescriptor));
    }

} // namespace evc::backend::jasmin::jvm

#endif // EVC_SRC_BACKEND_JASMIN_JVM_HPP
