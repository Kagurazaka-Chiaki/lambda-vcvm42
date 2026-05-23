#include <algorithm>

#include "doctest.h"

#include "ir/nodes/module.hpp"

#include "test_support.hpp"

TEST_CASE("ir builder represents calls and returns") {
    auto const module = evc::tests::buildIrFixture("jasmin/basic.vc");

    CHECK(module.functions.size() == 2);
    auto const main_iterator =
        std::ranges::find_if(module.functions, [](auto const &function) { return function.name == "main"; });
    CHECK(main_iterator != module.functions.end());
    if (main_iterator == module.functions.end()) { return; }
    auto const &main = *main_iterator;
    CHECK(module.name == "basic");
    CHECK(main.name == "main");
    CHECK_FALSE(main.blocks.empty());
    CHECK(main.locals.size() == 1);
    CHECK(evc::tests::hasInstruction(main, evc::ir::nodes::InstructionKind::Call));
    CHECK(evc::tests::hasInstruction(main, evc::ir::nodes::InstructionKind::Return));
    CHECK_FALSE(std::ranges::any_of(main.blocks.front().instructions, [](auto const &instruction) {
        return instruction.kind == evc::ir::nodes::InstructionKind::Return && !instruction.operands.empty();
    }));
}

TEST_CASE("ir builder represents arrays and global initializers") {
    auto const array_module = evc::tests::buildIrFixture("jasmin/array.vc");
    CHECK(array_module.functions.size() == 1);
    if (!array_module.functions.empty()) {
        auto const &main = array_module.functions.front();
        CHECK(main.locals.size() == 1);
        CHECK(main.locals.front().type.kind == evc::ir::nodes::ValueType::Array);
        CHECK(evc::tests::hasInstruction(main, evc::ir::nodes::InstructionKind::ArrayAccess));
        CHECK(evc::tests::hasInstruction(main, evc::ir::nodes::InstructionKind::ArrayStore));
        CHECK(evc::tests::hasInstruction(main, evc::ir::nodes::InstructionKind::Return));
    }

    auto const global_init_module = evc::tests::buildIrFixture("jasmin/global.vc");
    CHECK(global_init_module.globals.size() == 2);
    CHECK(std::ranges::all_of(global_init_module.globals, [](auto const &global) { return global.has_initializer; }));
    CHECK_FALSE(global_init_module.global_initializers.empty());
    CHECK(global_init_module.global_initializer_groups.size() == 2);
    CHECK(std::ranges::any_of(global_init_module.global_initializers, [](auto const &instruction) {
        return instruction.kind == evc::ir::nodes::InstructionKind::Store;
    }));
    CHECK(std::ranges::any_of(global_init_module.global_initializers, [](auto const &instruction) {
        return instruction.kind == evc::ir::nodes::InstructionKind::IntToFloat;
    }));
}
