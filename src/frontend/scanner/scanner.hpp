#ifndef EVC_SRC_FRONTEND_SCANNER_SCANNER_HPP
#define EVC_SRC_FRONTEND_SCANNER_SCANNER_HPP

#include <cstddef>
#include <string>

#include "frontend/scanner/token.hpp"
#include "support/diag/diagnostic_engine.hpp"
#include "support/source/source_file.hpp"

namespace evc::frontend::scanner {

    class Scanner {
      public:
        explicit Scanner(support::source::SourceFile const &source, support::diag::DiagnosticEngine *diagnostics = nullptr);

        [[nodiscard]] auto next() -> Token;

      private:
        [[nodiscard]] auto        peek(std::size_t offset = 0) const -> char;
        [[nodiscard]] auto        isEof() const -> bool;
        [[nodiscard]] static auto isSpace(char value) -> bool;
        [[nodiscard]] static auto isLetter(char value) -> bool;
        [[nodiscard]] static auto isDigit(char value) -> bool;
        [[nodiscard]] static auto isValidEscape(char value) -> bool;
        [[nodiscard]] static auto convertEscape(char value) -> char;

        void advance(bool record);
        void skipSpaceAndComments();
        void report(support::source::SourceSpan span, std::string message);

        [[nodiscard]] auto scanIdentifier() -> TokenKind;
        [[nodiscard]] auto scanNumber() -> TokenKind;
        [[nodiscard]] auto scanFraction() -> TokenKind;
        [[nodiscard]] auto scanString() -> TokenKind;
        [[nodiscard]] auto scanToken() -> TokenKind;

        support::source::SourceFile const &source_;
        support::diag::DiagnosticEngine   *diagnostics_ = nullptr;
        std::size_t                        index_       = 0;
        int                                line_        = 1;
        int                                column_      = 1;
        std::string                        spelling_;
    };

} // namespace evc::frontend::scanner

#endif // EVC_SRC_FRONTEND_SCANNER_SCANNER_HPP
