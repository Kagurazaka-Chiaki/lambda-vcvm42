#include "doctest.h"

#include "test_support.hpp"

TEST_CASE("jasmin backend emits class methods and scalar key instructions") {
    auto const output = evc::tests::emitJasminFixture("jasmin/basic.vc");

    CHECK(output.find(".class public basic") != std::string::npos);
    CHECK(output.find(".super java/lang/Object") != std::string::npos);
    CHECK(output.find(".method public <init>()V") != std::string::npos);
    CHECK(output.find(".method public static main([Ljava/lang/String;)V") != std::string::npos);
    CHECK(output.find(".method square(I)I") != std::string::npos);
    CHECK(output.find("invokevirtual basic/square(I)I") != std::string::npos);
    CHECK(output.find("invokestatic EVC/lang/System/putIntLn(I)V") != std::string::npos);
    CHECK(output.find(".limit stack ") != std::string::npos);
    CHECK(output.find("ireturn") != std::string::npos);
}

TEST_CASE("jasmin backend emits array and global initializer instructions") {
    auto const array_output = evc::tests::emitJasminFixture("jasmin/array.vc");
    CHECK(array_output.find("newarray int") != std::string::npos);
    CHECK(array_output.find("iconst_3\n  newarray int") != std::string::npos);
    CHECK(array_output.find("iastore") != std::string::npos);
    CHECK(array_output.find("iaload") != std::string::npos);

    auto const global_output = evc::tests::emitJasminFixture("jasmin/global.vc");
    CHECK(global_output.find(".field static counter I") != std::string::npos);
    CHECK(global_output.find(".field static scale F") != std::string::npos);
    CHECK(evc::tests::countOccurrences(global_output, "putstatic global/counter I") == 1);
    CHECK(evc::tests::countOccurrences(global_output, "putstatic global/scale F") == 1);
    CHECK(global_output.find("i2f") != std::string::npos);
    auto const global_clinit_position = global_output.find(".method static <clinit>()V");
    auto const constructor_position   = global_output.find(".method public <init>()V");
    CHECK(global_clinit_position < constructor_position);
}
