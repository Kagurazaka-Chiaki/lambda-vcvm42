#ifndef EVC_TESTS_UNIT_TEST_SUPPORT_HPP
#define EVC_TESTS_UNIT_TEST_SUPPORT_HPP

#include <array>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

#include "frontend/ast/program.hpp"
#include "ir/nodes/module.hpp"

namespace evc::tests {

    [[nodiscard]] auto fixturePath(std::string_view relative_path) -> std::filesystem::path;
    [[nodiscard]] auto readText(std::filesystem::path const &path) -> std::string;
    [[nodiscard]] auto normalizeNewlines(std::string text) -> std::string;
    [[nodiscard]] auto countOccurrences(std::string_view text, std::string_view needle) -> std::size_t;
    [[nodiscard]] auto scanDebugOutput(std::string_view relative_path) -> std::string;
    [[nodiscard]] auto parseSource(std::string_view text) -> evc::frontend::ast::Program;
    [[nodiscard]] auto checkerCodes(std::string_view relative_path) -> std::vector<std::string>;
    [[nodiscard]] auto containsCode(std::vector<std::string> const &codes, std::string_view code) -> bool;
    [[nodiscard]] auto buildIrFixture(std::string_view relative_path) -> evc::ir::nodes::Module;
    [[nodiscard]] auto hasInstruction(evc::ir::nodes::Function const &function, evc::ir::nodes::InstructionKind kind)
        -> bool;
    [[nodiscard]] auto emitJasminFixture(std::string_view relative_path) -> std::string;

} // namespace evc::tests

#endif // EVC_TESTS_UNIT_TEST_SUPPORT_HPP
