# gecko-qkd — top-level build file.
#
# CMake does not build anything itself: it *generates* a build for your
# platform (Ninja, Make, Visual Studio...). You describe targets here
# (libraries, programs, tests) and how they depend on each other.
cmake_minimum_required(VERSION 3.25)

project(gecko_qkd
    VERSION 0.1.0
    DESCRIPTION "A beginner-friendly BB84 quantum key distribution simulator"
    LANGUAGES CXX)

# C++20 itself is requested per target (target_compile_features in
# src/CMakeLists.txt). Here we only ask for plain ISO C++, no GNU dialect.
set(CMAKE_CXX_EXTENSIONS OFF)

# PROJECT_IS_TOP_LEVEL is false when another project pulls gecko-qkd in as a
# dependency; then we don't build our tests or change their settings.
option(GECKO_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})
option(GECKO_WARNINGS_AS_ERRORS "Treat compiler warnings as errors (used in CI)" OFF)

# One place that says "how strict is the compiler". Every target we own
# links this interface library, so they all get the same warnings.
add_library(gecko_warnings INTERFACE)
if(MSVC)
    target_compile_options(gecko_warnings INTERFACE /W4 /permissive- /utf-8)
    if(GECKO_WARNINGS_AS_ERRORS)
        target_compile_options(gecko_warnings INTERFACE /WX)
    endif()
else()
    target_compile_options(gecko_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow)
    if(GECKO_WARNINGS_AS_ERRORS)
        target_compile_options(gecko_warnings INTERFACE -Werror)
    endif()
endif()

add_subdirectory(src)
add_subdirectory(apps)

if(GECKO_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
