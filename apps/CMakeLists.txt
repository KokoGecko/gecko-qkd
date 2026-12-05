# The `bb84` command-line program. For milestone 1 it runs one fixed
# simulation; the real option parser (--n, --eve, --seed...) arrives in M3.
add_executable(bb84 bb84/main.cpp)
target_link_libraries(bb84 PRIVATE gecko::qkd gecko_warnings)
