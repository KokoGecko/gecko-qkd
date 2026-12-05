# Unit tests use doctest, a single-header test framework. It is a *test*
# dependency only: the simulator core never sees it.
include(FetchContent)
FetchContent_Declare(doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG        2d0a9359a60c51affe2a9bebb1be1dca47868151 # v2.5.3 (a commit can't move; a tag can)
    SYSTEM) # SYSTEM: our strict warnings don't apply to doctest's own code
FetchContent_MakeAvailable(doctest)

# doctest's main() is compiled once, then shared by every test program.
add_library(gecko_test_main STATIC doctest_main.cpp)
target_link_libraries(gecko_test_main PUBLIC doctest::doctest gecko::qkd)
# Make doctest include the real <string>, <ostream>... instead of its own
# forward declarations, which newer standard libraries reject.
target_compile_definitions(gecko_test_main PUBLIC DOCTEST_CONFIG_USE_STD_HEADERS)

# gecko_add_test(<name> [YOUR_TURN])
#   Builds tests/<name>.cpp into its own program and registers it with
#   CTest. One program per concept means `ctest` tells you exactly which
#   concept is broken. YOUR_TURN marks tests that stay red until you solve
#   that milestone's exercise (run them with: ctest -L your-turn).
function(gecko_add_test name)
    cmake_parse_arguments(ARG "YOUR_TURN" "" "" ${ARGN})
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE gecko_test_main gecko_warnings)
    add_test(NAME ${name} COMMAND ${name})
    # An accidental infinite loop fails after a minute instead of hanging.
    set_tests_properties(${name} PROPERTIES TIMEOUT 60)
    if(ARG_YOUR_TURN)
        set_tests_properties(${name} PROPERTIES LABELS "your-turn")
    else()
        set_tests_properties(${name} PROPERTIES LABELS "core")
    endif()
endfunction()

gecko_add_test(test_basis)
gecko_add_test(test_random)
gecko_add_test(test_alice)
gecko_add_test(test_measure YOUR_TURN)
gecko_add_test(test_bob YOUR_TURN)
gecko_add_test(test_sifting YOUR_TURN)
