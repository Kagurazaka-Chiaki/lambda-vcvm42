#include "support/diag/diagnostic_engine.hpp"

#include <utility>

namespace evc::support::diag {

    void DiagnosticEngine::report(std::string message) {
        last_message_ = std::move(message);
        diagnostics_.push_back({.message = last_message_});
    }

    void DiagnosticEngine::report(support::source::SourceSpan span, std::string message) {
        last_message_ = std::move(message);
        diagnostics_.push_back({.span = span, .message = last_message_});
    }

    auto DiagnosticEngine::lastMessage() const -> std::string const & {
        return last_message_;
    }

    auto DiagnosticEngine::diagnostics() const -> std::vector<Diagnostic> const & {
        return diagnostics_;
    }

    auto DiagnosticEngine::errorCount() const -> std::size_t {
        return diagnostics_.size();
    }

    auto DiagnosticEngine::empty() const -> bool {
        return diagnostics_.empty();
    }

    void DiagnosticEngine::clear() {
        last_message_.clear();
        diagnostics_.clear();
    }

} // namespace evc::support::diag
