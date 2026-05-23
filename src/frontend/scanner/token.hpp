#ifndef EVC_SRC_FRONTEND_SCANNER_TOKEN_HPP
#define EVC_SRC_FRONTEND_SCANNER_TOKEN_HPP

#include <string>
#include <string_view>

#include "support/source/source_file.hpp"

namespace evc::frontend::scanner {

    enum class TokenKind {
        Boolean,
        Break,
        Continue,
        Else,
        Float,
        For,
        If,
        Int,
        Return,
        Void,
        While,
        Plus,
        Minus,
        Star,
        Slash,
        Not,
        NotEqual,
        Equal,
        EqualEqual,
        Less,
        LessEqual,
        Greater,
        GreaterEqual,
        AndAnd,
        OrOr,
        LeftBrace,
        RightBrace,
        LeftParen,
        RightParen,
        LeftBracket,
        RightBracket,
        Semicolon,
        Comma,
        Identifier,
        IntLiteral,
        FloatLiteral,
        BooleanLiteral,
        StringLiteral,
        Error,
        EndOfFile,
        Ampersand,
        Count,
    };

    struct Token {
        TokenKind                   kind = TokenKind::EndOfFile;
        std::string                 spelling;
        support::source::SourceSpan span{};
    };

    [[nodiscard]] auto tokenKindName(TokenKind kind) noexcept -> std::string_view;
    [[nodiscard]] auto tokenKindNumber(TokenKind kind) noexcept -> int;
    [[nodiscard]] auto classifyIdentifier(std::string_view spelling) noexcept -> TokenKind;
    [[nodiscard]] auto formatDebug(Token const &token) -> std::string;

} // namespace evc::frontend::scanner

#endif // EVC_SRC_FRONTEND_SCANNER_TOKEN_HPP
