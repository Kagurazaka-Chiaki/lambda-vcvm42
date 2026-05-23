#ifndef EVC_SRC_SEMA_CHECKER_CHECKER_HPP
#define EVC_SRC_SEMA_CHECKER_CHECKER_HPP

#include <string>
#include <vector>

#include "frontend/ast/program.hpp"
#include "support/source/source_file.hpp"

namespace evc::sema::checker {

    struct Diagnostic {
        support::source::SourceSpan span{};
        std::string                 code;
        std::string                 message;
    };

    class Checker {
      public:
        [[nodiscard]] auto check(frontend::ast::Program const &unit) const -> bool;
        [[nodiscard]] auto diagnostics() const -> std::vector<Diagnostic> const &;

      private:
        mutable std::vector<Diagnostic> diagnostics_;
    };

} // namespace evc::sema::checker

#endif // EVC_SRC_SEMA_CHECKER_CHECKER_HPP
