#include "doctest.h"

#include "frontend/parser/parser.hpp"
#include "sema/checker/checker.hpp"
#include "support/source/source_file.hpp"

#include "test_support.hpp"

TEST_CASE("checker accepts valid sample fixture") {
    auto const                       path = evc::tests::fixturePath("checker/valid.vc");
    evc::support::source::SourceFile source{.path = path.string(), .text = evc::tests::readText(path)};
    evc::frontend::parser::Parser    parser;
    auto const                       unit = parser.parse(source);
    evc::sema::checker::Checker      checker;

    CHECK(checker.check(unit));
    CHECK(checker.diagnostics().empty());
}

TEST_CASE("checker reports selected sample error codes") {
    auto const codes = evc::tests::checkerCodes("checker/invalid.vc");

    CHECK(evc::tests::containsCode(codes, "*2"));
    CHECK(evc::tests::containsCode(codes, "*5"));
    CHECK(evc::tests::containsCode(codes, "*8"));
}
