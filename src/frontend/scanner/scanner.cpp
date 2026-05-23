#include "frontend/scanner/scanner.hpp"

#include <utility>

namespace evc::frontend::scanner {

    namespace {

        constexpr char kEofChar  = '\0';
        constexpr int  kTabWidth = 8;

    } // namespace

    Scanner::Scanner(support::source::SourceFile const &source, support::diag::DiagnosticEngine *diagnostics)
        : source_{source}, diagnostics_{diagnostics} {
    }

    auto Scanner::peek(std::size_t offset) const -> char {
        auto const position = index_ + offset;
        if (position >= source_.text.size()) {
            return kEofChar;
        }
        return source_.text[position];
    }

    auto Scanner::isEof() const -> bool {
        return peek() == kEofChar;
    }

    auto Scanner::isSpace(char value) -> bool {
        return value == ' ' || value == '\n' || value == '\r' || value == '\t' || value == '\f';
    }

    auto Scanner::isLetter(char value) -> bool {
        return (value >= 'a' && value <= 'z') || (value >= 'A' && value <= 'Z');
    }

    auto Scanner::isDigit(char value) -> bool {
        return value >= '0' && value <= '9';
    }

    auto Scanner::isValidEscape(char value) -> bool {
        switch (value) {
            case 'b':
            case 'f':
            case 'n':
            case 'r':
            case 't':
            case '\'':
            case '"':
            case '\\':
                return true;
            default:
                return false;
        }
    }

    auto Scanner::convertEscape(char value) -> char {
        switch (value) {
            case 'b':
                return '\b';
            case 'f':
                return '\f';
            case 'n':
                return '\n';
            case 'r':
                return '\r';
            case 't':
                return '\t';
            case '\'':
                return '\'';
            case '"':
                return '"';
            case '\\':
                return '\\';
            default:
                return value;
        }
    }

    void Scanner::advance(bool record) {
        auto const current = peek();
        if (record) {
            spelling_.push_back(current == kEofChar ? '$' : current);
        }

        if (current != kEofChar) {
            ++index_;
        }

        if (current == '\n') {
            ++line_;
            column_ = 1;
        } else if (current == '\t') {
            column_ += kTabWidth - ((column_ - 1) % kTabWidth);
        } else {
            ++column_;
        }
    }

    void Scanner::skipSpaceAndComments() {
        while (true) {
            while (isSpace(peek())) {
                advance(false);
            }

            if (peek() != '/') {
                return;
            }

            auto const comment_line   = line_;
            auto const comment_column = column_;
            if (peek(1) == '/') {
                advance(false);
                advance(false);
                while (!isEof() && peek() != '\n') {
                    advance(false);
                }
                continue;
            }

            if (peek(1) == '*') {
                advance(false);
                advance(false);
                while (true) {
                    if (isEof()) {
                        report({
                                   .start  = {comment_line, comment_column},
                                   .finish = {comment_line, comment_column}
                        },
                               ": unterminated comment");
                        return;
                    }
                    if (peek() == '*' && peek(1) == '/') {
                        advance(false);
                        advance(false);
                        break;
                    }
                    advance(false);
                }
                continue;
            }

            return;
        }
    }

    void Scanner::report(support::source::SourceSpan span, std::string message) {
        if (diagnostics_ != nullptr) {
            diagnostics_->report(span, std::move(message));
        }
    }

    auto Scanner::scanIdentifier() -> TokenKind {
        while (isLetter(peek()) || isDigit(peek()) || peek() == '_') {
            advance(true);
        }
        return classifyIdentifier(spelling_);
    }

    auto Scanner::scanNumber() -> TokenKind {
        auto is_float = false;

        while (isDigit(peek())) {
            advance(true);
        }

        if (peek() == '.') {
            is_float = true;
            advance(true);
            while (isDigit(peek())) {
                advance(true);
            }
        }

        if (peek() == 'e' || peek() == 'E') {
            auto exponent_has_digits = false;
            if (peek(1) == '+' || peek(1) == '-') {
                exponent_has_digits = isDigit(peek(2));
            } else {
                exponent_has_digits = isDigit(peek(1));
            }

            if (exponent_has_digits) {
                is_float = true;
                advance(true);
                if (peek() == '+' || peek() == '-') {
                    advance(true);
                }
                while (isDigit(peek())) {
                    advance(true);
                }
            }
        }

        return is_float ? TokenKind::FloatLiteral : TokenKind::IntLiteral;
    }

    auto Scanner::scanFraction() -> TokenKind {
        advance(true);
        while (isDigit(peek())) {
            advance(true);
        }

        if (peek() == 'e' || peek() == 'E') {
            advance(true);
            if (peek() == '+' || peek() == '-') {
                advance(true);
            }
            while (isDigit(peek())) {
                advance(true);
            }
        }

        return TokenKind::FloatLiteral;
    }

    auto Scanner::scanString() -> TokenKind {
        support::source::SourceSpan const string_start{
            .start  = {line_, column_},
            .finish = {line_, column_},
        };

        advance(false);
        while (true) {
            if (peek() == '"') {
                advance(false);
                break;
            }
            if (peek() == '\n' || isEof()) {
                report(string_start, spelling_ + ": unterminated string");
                break;
            }
            if (peek() == '\\') {
                advance(false);
                auto const escaped = peek();
                if (isValidEscape(escaped)) {
                    spelling_.push_back(convertEscape(escaped));
                    advance(false);
                } else {
                    spelling_.push_back('\\');
                    spelling_.push_back(escaped);
                    support::source::SourceSpan const escape_span{
                        .start  = string_start.start,
                        .finish = {line_, column_ > 1 ? column_ - 1 : column_},
                    };
                    report(escape_span, std::string{"\\"} + escaped + ": illegal escape character");
                    advance(false);
                }
                continue;
            }
            advance(true);
        }

        return TokenKind::StringLiteral;
    }

    auto Scanner::scanToken() -> TokenKind {
        switch (peek()) {
            case '{':
                advance(true);
                return TokenKind::LeftBrace;
            case '}':
                advance(true);
                return TokenKind::RightBrace;
            case '(':
                advance(true);
                return TokenKind::LeftParen;
            case ')':
                advance(true);
                return TokenKind::RightParen;
            case '[':
                advance(true);
                return TokenKind::LeftBracket;
            case ']':
                advance(true);
                return TokenKind::RightBracket;
            case ';':
                advance(true);
                return TokenKind::Semicolon;
            case ',':
                advance(true);
                return TokenKind::Comma;
            case '+':
                advance(true);
                return TokenKind::Plus;
            case '-':
                advance(true);
                return TokenKind::Minus;
            case '*':
                advance(true);
                return TokenKind::Star;
            case '/':
                advance(true);
                return TokenKind::Slash;
            case '!':
                advance(true);
                if (peek() == '=') {
                    advance(true);
                    return TokenKind::NotEqual;
                }
                return TokenKind::Not;
            case '=':
                advance(true);
                if (peek() == '=') {
                    advance(true);
                    return TokenKind::EqualEqual;
                }
                return TokenKind::Equal;
            case '<':
                advance(true);
                if (peek() == '=') {
                    advance(true);
                    return TokenKind::LessEqual;
                }
                return TokenKind::Less;
            case '>':
                advance(true);
                if (peek() == '=') {
                    advance(true);
                    return TokenKind::GreaterEqual;
                }
                return TokenKind::Greater;
            case '&':
                advance(true);
                if (peek() == '&') {
                    advance(true);
                    return TokenKind::AndAnd;
                }
                return TokenKind::Ampersand;
            case '|':
                advance(true);
                if (peek() == '|') {
                    advance(true);
                    return TokenKind::OrOr;
                }
                return TokenKind::Error;
            case kEofChar:
                advance(true);
                return TokenKind::EndOfFile;
            case '.':
                if (isDigit(peek(1))) {
                    return scanFraction();
                }
                advance(true);
                return TokenKind::Error;
            case '"':
                return scanString();
            case '\\':
                advance(true);
                return TokenKind::Error;
            default:
                if (isLetter(peek()) || peek() == '_') {
                    return scanIdentifier();
                }
                if (isDigit(peek())) {
                    return scanNumber();
                }
                advance(true);
                return TokenKind::Error;
        }
    }

    auto Scanner::next() -> Token {
        spelling_.clear();
        skipSpaceAndComments();

        support::source::SourcePosition const start{line_, column_};
        auto const                            kind = scanToken();
        support::source::SourcePosition const finish{
            line_,
            column_ > 1 ? column_ - 1 : column_,
        };

        return {
            .kind     = kind,
            .spelling = spelling_,
            .span     = {.start = start, .finish = finish}
        };
    }

} // namespace evc::frontend::scanner
