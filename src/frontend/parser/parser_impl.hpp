#ifndef EVC_SRC_FRONTEND_PARSER_PARSER_IMPL_HPP
#define EVC_SRC_FRONTEND_PARSER_PARSER_IMPL_HPP

#include "frontend/ast/program.hpp"
#include "support/source/source_file.hpp"

namespace evc::frontend::parser::detail {

    // parser.cpp 的内部入口。递归下降实现细节放在 parser_impl.cpp。
    [[nodiscard]] auto parseProgram(evc::support::source::SourceFile const &source)
        -> ast::Program;

} // namespace evc::frontend::parser::detail

#endif // EVC_SRC_FRONTEND_PARSER_PARSER_IMPL_HPP
