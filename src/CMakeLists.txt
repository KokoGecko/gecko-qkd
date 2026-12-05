# The simulator core: a static library with no dependencies beyond the
# C++ standard library. The CLI app and the tests both link against it,
# so the physics is written once and tested directly.
add_library(gecko_qkd STATIC
    basis.cpp
    photon.cpp
    alice.cpp
    bob.cpp
    sifting.cpp
)
add_library(gecko::qkd ALIAS gecko_qkd)

# PUBLIC: anyone who links gecko_qkd can #include <gecko/...> too.
target_include_directories(gecko_qkd PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_features(gecko_qkd PUBLIC cxx_std_20)
target_link_libraries(gecko_qkd PRIVATE gecko_warnings)
