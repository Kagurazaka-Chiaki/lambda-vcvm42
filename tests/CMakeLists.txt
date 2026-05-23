if(NOT EXISTS "${PROJECT_SOURCE_DIR}/third_party/doctest/doctest/doctest.h")
    message(FATAL_ERROR "doctest submodule is missing. Run: git submodule update --init --recursive")
endif()

add_library(evc_doctest INTERFACE)
target_include_directories(evc_doctest INTERFACE "${PROJECT_SOURCE_DIR}/third_party/doctest/doctest")

add_executable(evc_unit_tests
    unit/ast_parser_tests.cpp
    unit/checker_tests.cpp
    unit/ir_tests.cpp
    unit/jasmin_backend_tests.cpp
    unit/scanner_tests.cpp
    unit/support_tests.cpp
    unit/test_main.cpp
    unit/test_support.cpp
)
target_compile_features(evc_unit_tests PRIVATE cxx_std_23)
target_compile_definitions(evc_unit_tests
    PRIVATE
        EVC_TEST_FIXTURE_DIR="${PROJECT_SOURCE_DIR}/tests/sample"
)
target_link_libraries(evc_unit_tests
    PRIVATE
        evc_doctest
        evc_frontend
        evc_sema
        evc_ir
        evc_backend
)

add_test(NAME evc-unit-tests COMMAND evc_unit_tests)
