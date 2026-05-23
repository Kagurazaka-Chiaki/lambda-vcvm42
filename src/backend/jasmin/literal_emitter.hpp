#ifndef EVC_SRC_BACKEND_JASMIN_LITERAL_EMITTER_HPP
#define EVC_SRC_BACKEND_JASMIN_LITERAL_EMITTER_HPP

#include <optional>
#include <string>
#include <string_view>

namespace evc::backend::jasmin {

    class JasminWriter;

    [[nodiscard]] auto parseIntLiteral(std::string_view spelling) -> std::optional<int>;
    [[nodiscard]] auto parseFloatLiteral(std::string_view spelling) -> std::optional<float>;
    void               emitIntConstant(int value, JasminWriter &writer);
    void               emitFloatConstant(float value, std::string const &spelling, JasminWriter &writer);
    [[nodiscard]] auto quotedStringLiteral(std::string const &literal) -> std::string;

} // namespace evc::backend::jasmin

#endif // EVC_SRC_BACKEND_JASMIN_LITERAL_EMITTER_HPP
