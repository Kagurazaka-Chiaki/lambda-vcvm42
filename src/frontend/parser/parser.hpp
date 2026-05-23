#ifndef EVC_SRC_FRONTEND_PARSER_PARSER_HPP
#define EVC_SRC_FRONTEND_PARSER_PARSER_HPP

#include "frontend/ast/program.hpp"
#include "support/source/source_file.hpp"

namespace evc::frontend::parser {

    class Parser {
      public:
        [[nodiscard]] auto parse() const -> ast::Program;
        [[nodiscard]] auto parse(evc::support::source::SourceFile const &source) const -> ast::Program;
    };

} // namespace evc::frontend::parser

#endif // EVC_SRC_FRONTEND_PARSER_PARSER_HPP
