#include "gecko/sifting.hpp"

#include <stdexcept>

namespace gecko {

// YOUR TURN (exercise 3 of 3) ------------------------------------------
// 1. If the four spans don't all have the same size(), throw
//    std::invalid_argument with a message saying what was wrong.
// 2. Walk through every position i. Where the bases match, append
//    alice_bits[i], bob_bits[i] and i to the three vectors of the result.
// 3. Return the result.
// Tests: tests/test_sifting.cpp
// Run:   cmake --build --preset dev
//        ctest --preset dev -R sifting
//
// Hint: start with `SiftedKeys result;` and finish with `return result;`.
// Indexing a span works just like a vector: alice_bits[i].
SiftedKeys sift(std::span<const Bit> alice_bits,
                std::span<const Basis> alice_bases,
                std::span<const Bit> bob_bits,
                std::span<const Basis> bob_bases) {
    (void)alice_bits;
    (void)alice_bases;
    (void)bob_bits;
    (void)bob_bases;
    throw std::logic_error("YOUR TURN: sift() is not written yet (src/sifting.cpp)");
}

} // namespace gecko
