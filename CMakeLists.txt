cmake_minimum_required(VERSION 3.31)

project(EVC VERSION 0.1.0 LANGUAGES CXX)

# CTEST_TARGETS_ADDED 1
set_property(GLOBAL PROPERTY CTEST_TARGETS_ADDED 1)

include(CTest)
enable_testing()

add_subdirectory(src)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
