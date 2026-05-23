#include "test_support.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>

#include "doctest.h"

#include "backend/jasmin/jasmin_backend.hpp"
#include "frontend/parser/parser.hpp"
#include "frontend/scanner/scanner.hpp"
#include "frontend/scanner/token.hpp"
#include "ir/builder/module_builder.hpp"
#include "sema/checker/checker.hpp"
#include "support/diag/diagnostic_engine.hpp"
#include "support/source/source_file.hpp"

namespace evc::tests {

    auto fixturePath(std::string_view relative_path) -> std::filesystem::path {
        return std::filesystem::path{EVC_TEST_FIXTURE_DIR} / std::filesystem::path{relative_path};
    }

    auto readText(std::filesystem::path const &path) -> std::string {
        std::ifstream input{path, std::ios::binary};
        return {std::istreambuf_iterator<char>{input}, std::istreambuf_iterator<char>{}};
    }

    auto normalizeNewlines(std::string text) -> std::string {
        std::string normalized;
        normalized.reserve(text.size());
        for (std::size_t index = 0; index < text.size(); ++index) {
            if (text[index] == '\r') {
                if (index + 1 < text.size() && text[index + 1] == '\n') { continue; }
                normalized.push_back('\n');
            } else {
                normalized.push_back(text[index]);
            }
        }
        return normalized;
    }

    auto countOccurrences(std::string_view text, std::string_view needle) -> std::size_t {
        std::size_t count  = 0;
        std::size_t offset = 0;
        while ((offset = text.find(needle, offset)) != std::string_view::npos) {
            ++count;
            offset += needle.size();
        }
        return count;
    }

    auto scanDebugOutput(std::string_view relative_path) -> std::string {
        auto const                           path = fixturePath(relative_path);
        evc::support::source::SourceFile     source{.path = path.string(), .text = readText(path)};
        evc::support::diag::DiagnosticEngine diagnostics;
        evc::frontend::scanner::Scanner      scanner{source, &diagnostics};

        std::ostringstream output;
        output << "======= The VC compiler =======\n";
        std::size_t emitted_diagnostics = 0;
        while (true) {
            auto const  token               = scanner.next();
            auto const &current_diagnostics = diagnostics.diagnostics();
            while (emitted_diagnostics < current_diagnostics.size()) {
                auto const &diagnostic = current_diagnostics[emitted_diagnostics++];
                output << "ERROR: " << evc::support::source::formatSourceSpan(diagnostic.span) << ": "
                       << diagnostic.message << '\n';
            }
            output << evc::frontend::scanner::formatDebug(token) << '\n';
            if (token.kind == evc::frontend::scanner::TokenKind::EndOfFile) { break; }
        }
        return output.str();
    }

    auto parseSource(std::string_view text) -> evc::frontend::ast::Program {
        evc::support::source::SourceFile source{.path = "memory.vc", .text = std::string{text}};
        evc::frontend::parser::Parser    parser;
        return parser.parse(source);
    }

    auto checkerCodes(std::string_view relative_path) -> std::vector<std::string> {
        auto const                       path = fixturePath(relative_path);
        evc::support::source::SourceFile source{.path = path.string(), .text = readText(path)};
        evc::frontend::parser::Parser    parser;
        auto const                       unit = parser.parse(source);
        evc::sema::checker::Checker      checker;
        (void) checker.check(unit);

        std::vector<std::string> codes;
        for (auto const &diagnostic: checker.diagnostics()) { codes.push_back(diagnostic.code); }
        return codes;
    }

    auto containsCode(std::vector<std::string> const &codes, std::string_view code) -> bool {
        return std::ranges::find(codes, std::string{code}) != codes.end();
    }

    auto buildIrFixture(std::string_view relative_path) -> evc::ir::nodes::Module {
        auto const                       path = fixturePath(relative_path);
        evc::support::source::SourceFile source{.path = path.string(), .text = readText(path)};
        evc::frontend::parser::Parser    parser;
        auto const                       unit = parser.parse(source);
        evc::sema::checker::Checker      checker;
        CHECK(checker.check(unit));

        evc::ir::builder::ModuleBuilder builder;
        return builder.build(unit);
    }

    auto hasInstruction(evc::ir::nodes::Function const &function, evc::ir::nodes::InstructionKind kind) -> bool {
        for (auto const &block: function.blocks) {
            if (std::ranges::any_of(block.instructions, [kind](auto const &instruction) {
                    return instruction.kind == kind;
                })) {
                return true;
            }
        }
        return false;
    }

    auto emitJasminFixture(std::string_view relative_path) -> std::string {
        evc::backend::jasmin::JasminBackend backend;
        return backend.emit(buildIrFixture(relative_path));
    }

} // namespace evc::tests
