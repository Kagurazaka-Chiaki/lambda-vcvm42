#include "backend/jasmin/literal_emitter.hpp"

#include <array>
#include <charconv>

#include "backend/jasmin/jasmin_writer.hpp"
#include "backend/jasmin/jvm.hpp"

namespace evc::backend::jasmin {

    namespace {

        inline constexpr int kSmallIntConstantMin = -1;
        inline constexpr int kSmallIntConstantMax = 5;

        inline constexpr std::array<std::string_view, 7> kSmallIntConstantOpcodes{
            jvm::kIConstM1,
            jvm::kIConst0,
            jvm::kIConst1,
            jvm::kIConst2,
            jvm::kIConst3,
            jvm::kIConst4,
            jvm::kIConst5,
        };

    } // namespace

    auto parseIntLiteral(std::string_view spelling) -> std::optional<int> {
        int        value     = 0;
        auto const end       = spelling.data() + spelling.size();
        auto const [ptr, ec] = std::from_chars(spelling.data(), end, value);
        if (ec == std::errc{} && ptr == end) {
            return value;
        }
        return std::nullopt;
    }

    auto parseFloatLiteral(std::string_view spelling) -> std::optional<float> {
        float      value     = 0.0F;
        auto const end       = spelling.data() + spelling.size();
        auto const [ptr, ec] = std::from_chars(spelling.data(), end, value);
        if (ec == std::errc{} && ptr == end) {
            return value;
        }
        return std::nullopt;
    }

    void emitIntConstant(int value, JasminWriter &writer) {
        if (value >= kSmallIntConstantMin && value <= kSmallIntConstantMax) {
            writer.instruction(kSmallIntConstantOpcodes[static_cast<std::size_t>(value - kSmallIntConstantMin)]);
            return;
        }

        if (value >= jvm::kMinByteImmediate && value <= jvm::kMaxByteImmediate) {
            writer.instruction(jvm::kBIPush, ' ', value);
        } else if (value >= jvm::kMinShortImmediate && value <= jvm::kMaxShortImmediate) {
            writer.instruction(jvm::kSIPush, ' ', value);
        } else {
            writer.instruction(jvm::kLdc, ' ', value);
        }
    }

    void emitFloatConstant(float value, std::string const &spelling, JasminWriter &writer) {
        if (value == 0.0F) {
            writer.instruction(jvm::kFConst0);
        } else if (value == 1.0F) {
            writer.instruction(jvm::kFConst1);
        } else if (value == 2.0F) {
            writer.instruction(jvm::kFConst2);
        } else {
            writer.instruction(jvm::kLdc, ' ', spelling);
        }
    }

    auto quotedStringLiteral(std::string const &literal) -> std::string {
        std::string result;
        result.reserve(literal.size() + 2U);
        result.push_back('"');
        for (auto const ch: literal) {
            switch (ch) {
                case '\\':
                    result += "\\\\";
                    break;
                case '"':
                    result += "\\\"";
                    break;
                case '\n':
                    result += "\\n";
                    break;
                case '\r':
                    result += "\\r";
                    break;
                case '\t':
                    result += "\\t";
                    break;
                default:
                    result.push_back(ch);
                    break;
            }
        }
        result.push_back('"');
        return result;
    }

} // namespace evc::backend::jasmin
