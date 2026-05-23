#ifndef EVC_SRC_SUPPORT_DIAG_DIAGNOSTIC_ENGINE_HPP
#define EVC_SRC_SUPPORT_DIAG_DIAGNOSTIC_ENGINE_HPP

#include <string>
#include <vector>

#include "support/source/source_file.hpp"

namespace evc::support::diag {

    struct Diagnostic {
        support::source::SourceSpan span{};
        std::string                 message;
    };

    class DiagnosticEngine {
      public:
        void report(std::string message);
        void report(support::source::SourceSpan span, std::string message);

        [[nodiscard]] auto lastMessage() const -> std::string const &;
        [[nodiscard]] auto diagnostics() const -> std::vector<Diagnostic> const &;
        [[nodiscard]] auto errorCount() const -> std::size_t;
        [[nodiscard]] auto empty() const -> bool;
        void               clear();

      private:
        std::string             last_message_;
        std::vector<Diagnostic> diagnostics_;
    };

} // namespace evc::support::diag

#endif // EVC_SRC_SUPPORT_DIAG_DIAGNOSTIC_ENGINE_HPP
