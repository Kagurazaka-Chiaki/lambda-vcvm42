#include "doctest.h"

#include "frontend/scanner/scanner.hpp"
#include "frontend/scanner/token.hpp"
#include "support/source/source_file.hpp"

#include "test_support.hpp"

TEST_CASE("scanner token names are stable") {
    using evc::frontend::scanner::classifyIdentifier;
    using evc::frontend::scanner::TokenKind;
    using evc::frontend::scanner::tokenKindName;
    using evc::frontend::scanner::tokenKindNumber;

    CHECK(tokenKindName(TokenKind::Identifier) == "<id>");
    CHECK(tokenKindName(TokenKind::EndOfFile) == "$");
    CHECK(tokenKindName(TokenKind::Ampersand) == "&");
    CHECK(classifyIdentifier("while") == TokenKind::While);
    CHECK(classifyIdentifier("true") == TokenKind::BooleanLiteral);
    CHECK(classifyIdentifier("identifier") == TokenKind::Identifier);

    CHECK(tokenKindNumber(TokenKind::Boolean) == 0);
    CHECK(tokenKindNumber(TokenKind::For) == 5);
    CHECK(tokenKindNumber(TokenKind::Plus) == 11);
    CHECK(tokenKindNumber(TokenKind::AndAnd) == 23);
    CHECK(tokenKindNumber(TokenKind::Identifier) == 33);
    CHECK(tokenKindNumber(TokenKind::StringLiteral) == 37);
    CHECK(tokenKindNumber(TokenKind::EndOfFile) == 39);
    CHECK(tokenKindNumber(TokenKind::Ampersand) == 40);
}

TEST_CASE("scanner distinguishes ampersand and logical and") {
    evc::support::source::SourceFile source{.path = "memory", .text = "& && | ||"};
    evc::frontend::scanner::Scanner  scanner{source};

    CHECK(scanner.next().kind == evc::frontend::scanner::TokenKind::Ampersand);
    CHECK(scanner.next().kind == evc::frontend::scanner::TokenKind::AndAnd);
    CHECK(scanner.next().kind == evc::frontend::scanner::TokenKind::Error);
    CHECK(scanner.next().kind == evc::frontend::scanner::TokenKind::OrOr);
    CHECK(scanner.next().kind == evc::frontend::scanner::TokenKind::EndOfFile);
}

TEST_CASE("scanner reads the public sample fixture") {
    auto const output = evc::tests::scanDebugOutput("scanner/basic.vc");

    CHECK(output.find("spelling = \"main\"") != std::string::npos);
    CHECK(output.find("spelling = \"putIntLn\"") != std::string::npos);
    CHECK(output.find("spelling = \"42\"") == std::string::npos);
    CHECK(output.find("ERROR:") == std::string::npos);
}
