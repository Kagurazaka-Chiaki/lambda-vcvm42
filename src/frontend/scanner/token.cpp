#include "frontend/scanner/token.hpp"

#include <array>
#include <cstddef>
#include <sstream>

#include "support/source/source_file.hpp"

namespace evc::frontend::scanner {

    namespace {

        constexpr auto kTokenKindCount = static_cast<std::size_t>(TokenKind::Count);

        constexpr std::array<std::string_view, kTokenKindCount> kTokenKindNames{
            "boolean",
            "break",
            "continue",
            "else",
            "float",
            "for",
            "if",
            "int",
            "return",
            "void",
            "while",
            "+",
            "-",
            "*",
            "/",
            "!",
            "!=",
            "=",
            "==",
            "<",
            "<=",
            ">",
            ">=",
            "&&",
            "||",
            "{",
            "}",
            "(",
            ")",
            "[",
            "]",
            ";",
            ",",
            "<id>",
            "<int-literal>",
            "<float-literal>",
            "<boolean-literal>",
            "<string-literal>",
            "<error>",
            "$",
            "&",
        };

        static_assert(kTokenKindNames.size() == kTokenKindCount);

        [[nodiscard]] auto tokenKindIndex(TokenKind kind) noexcept -> std::size_t {
            return static_cast<std::size_t>(kind);
        }

    } // namespace

    auto tokenKindName(TokenKind kind) noexcept -> std::string_view {
        auto const index = tokenKindIndex(kind);
        if (index < kTokenKindNames.size()) {
            return kTokenKindNames[index];
        }
        return "unknown";
    }

    auto tokenKindNumber(TokenKind kind) noexcept -> int {
        auto const index = tokenKindIndex(kind);
        if (index < kTokenKindNames.size()) {
            return static_cast<int>(index);
        }
        return static_cast<int>(TokenKind::Error);
    }

    auto classifyIdentifier(std::string_view spelling) noexcept -> TokenKind {
        if (spelling == "boolean") {
            return TokenKind::Boolean;
        }
        if (spelling == "break") {
            return TokenKind::Break;
        }
        if (spelling == "continue") {
            return TokenKind::Continue;
        }
        if (spelling == "else") {
            return TokenKind::Else;
        }
        if (spelling == "float") {
            return TokenKind::Float;
        }
        if (spelling == "for") {
            return TokenKind::For;
        }
        if (spelling == "if") {
            return TokenKind::If;
        }
        if (spelling == "int") {
            return TokenKind::Int;
        }
        if (spelling == "return") {
            return TokenKind::Return;
        }
        if (spelling == "void") {
            return TokenKind::Void;
        }
        if (spelling == "while") {
            return TokenKind::While;
        }
        if (spelling == "true" || spelling == "false") {
            return TokenKind::BooleanLiteral;
        }
        return TokenKind::Identifier;
    }

    auto formatDebug(Token const &token) -> std::string {
        std::ostringstream output;
        output << "Kind = " << tokenKindNumber(token.kind) << " [" << tokenKindName(token.kind)
               << "], spelling = \"" << token.spelling << "\", position = "
               << support::source::formatSourceSpan(token.span);
        return output.str();
    }

} // namespace evc::frontend::scanner
