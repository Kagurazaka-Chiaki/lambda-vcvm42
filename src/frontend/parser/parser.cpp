#include "frontend/parser/parser.hpp"

#include <filesystem>

#include "frontend/parser/parser_impl.hpp"

namespace evc::frontend::parser {

    auto Parser::parse() const -> ast::Program {
        return {};
    }

    auto Parser::parse(evc::support::source::SourceFile const &source) const -> ast::Program {
        auto                        unit = detail::parseProgram(source);
        std::filesystem::path const path{source.path};
        auto const                  stem = path.stem().string();
        if (!stem.empty()) {
            unit.module_name = stem;
        }
        return unit;
    }

} // namespace evc::frontend::parser
