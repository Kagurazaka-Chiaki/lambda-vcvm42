#include <array>
#include <filesystem>

#include "doctest.h"

#include "sema/symbols/symbol_table.hpp"
#include "sema/types/type_system.hpp"
#include "support/diag/diagnostic_engine.hpp"
#include "support/source/source_file.hpp"

#include "test_support.hpp"

TEST_CASE("symbol table rejects duplicate declarations") {
    evc::sema::symbols::SymbolTable symbols;

    CHECK(symbols.declare("x"));
    CHECK_FALSE(symbols.declare("x"));
}

TEST_CASE("symbol table supports nested scopes") {
    evc::sema::symbols::SymbolTable symbols;

    CHECK(symbols.scopeDepth() == 1);
    CHECK(symbols.declare("x"));
    CHECK(symbols.contains("x"));

    symbols.openScope();
    CHECK(symbols.scopeDepth() == 2);
    CHECK(symbols.contains("x"));
    CHECK_FALSE(symbols.containsCurrentScope("x"));
    CHECK(symbols.declare("x"));
    CHECK(symbols.containsCurrentScope("x"));

    symbols.closeScope();
    CHECK(symbols.scopeDepth() == 1);
    CHECK(symbols.contains("x"));
}

TEST_CASE("type system models primitive pointer and array compatibility") {
    using evc::sema::types::TypeKind;
    using evc::sema::types::TypeSystem;

    auto const int_type      = TypeSystem::primitive(TypeKind::Int);
    auto const float_type    = TypeSystem::primitive(TypeKind::Float);
    auto const int_pointer   = TypeSystem::pointerTo(int_type);
    auto const float_pointer = TypeSystem::pointerTo(float_type);
    auto const int_array     = TypeSystem::arrayOf(int_type, 3U);

    CHECK(float_type.assignableFrom(int_type));
    CHECK_FALSE(int_type.assignableFrom(float_type));
    CHECK(int_pointer.equals(TypeSystem::pointerTo(int_type)));
    CHECK_FALSE(int_pointer.assignableFrom(float_pointer));
    CHECK(int_array.elementType().equals(int_type));
    CHECK(TypeSystem::canCoerceIntToFloat(float_type, int_type));
}

TEST_CASE("public sample fixtures are available") {
    constexpr std::array<std::string_view, 9> fixtures{
        "scanner/basic.vc",
        "parser/basic.vc",
        "checker/valid.vc",
        "checker/invalid.vc",
        "jasmin/basic.vc",
        "jasmin/array.vc",
        "jasmin/global.vc",
        "programs/basic.vc",
        "programs/gcd.vc",
    };

    for (auto const fixture: fixtures) { CHECK(std::filesystem::is_regular_file(evc::tests::fixturePath(fixture))); }
}

TEST_CASE("source spans and diagnostics record locations") {
    evc::support::source::SourceSpan const span{
        .start  = {.line = 2, .column = 3},
        .finish = {.line = 4, .column = 5},
    };
    CHECK(evc::support::source::formatSourceSpan(span) == "2(3)..4(5)");

    evc::support::diag::DiagnosticEngine diagnostics;
    diagnostics.report(span, "scanner error");
    CHECK(diagnostics.errorCount() == 1);
    CHECK(diagnostics.lastMessage() == "scanner error");
    CHECK(diagnostics.diagnostics().front().span.finish.column == 5);
}
