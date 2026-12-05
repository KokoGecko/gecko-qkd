// random.hpp — the ONE source of randomness in the simulator.
//
// WHY a single, explicitly-passed generator?
//   Physics experiments must be reproducible: "run it again with seed 42"
//   has to give the same key, bit for bit. So there is no global or hidden
//   random state anywhere. Every function that needs randomness takes an
//   `Rng&` parameter, and you can see in its signature that it does.
//
// WHY not std::uniform_int_distribution / std::bernoulli_distribution?
//   The C++ standard fixes the exact numbers std::mt19937_64 produces, but
//   NOT how the distributions turn those numbers into results. GCC, Clang
//   and MSVC give different answers for the same seed. Our helpers below
//   only use the engine's raw output, so seed 42 means the same run on
//   Linux, macOS and Windows.
#pragma once

#include <cstdint>
#include <random>

#include "gecko/bit.hpp"

namespace gecko {

// A thin wrapper around the 64-bit Mersenne Twister (std::mt19937_64:
// fast, well studied, output defined exactly by the C++ standard).
//
// Why wrap it instead of using the standard type directly? To make two
// easy mistakes impossible:
//   - Copying. If a function took `Rng rng` (by value) instead of `Rng&`,
//     it would get its own copy and replay the same "random" numbers as
//     the caller: silently correlated randomness. With the copy operations
//     deleted, that mistake is a compile error.
//   - Forgetting the seed. The constructor is `explicit` and takes the
//     seed, so `Rng rng;` doesn't compile and every run states its seed.
class Rng {
public:
    using Seed = std::uint64_t;

    explicit Rng(Seed seed) : engine_{seed} {}

    // `= delete` removes a function the compiler would otherwise write.
    Rng(const Rng&) = delete;
    Rng& operator=(const Rng&) = delete;

    // The next raw 64-bit random number.
    [[nodiscard]] std::uint64_t next() { return engine_(); }

private:
    std::mt19937_64 engine_;
};

// A fair coin: 0 or 1 with probability 1/2 each. Uses exactly one draw.
// `inline` lets us define the function in a header that many .cpp files
// include, without the linker complaining about duplicate definitions.
// [[nodiscard]]: ignoring the result would still advance the stream,
// which is almost certainly a bug.
[[nodiscard]] inline Bit random_bit(Rng& rng) {
    // Keep only the top bit of the 64. Any single bit of MT's output is a
    // fair coin; taking the top one is just a convention.
    constexpr int kTopBitShift = 63;
    return static_cast<Bit>(rng.next() >> kTopBitShift);
}

// A uniformly distributed real number in [0, 1). Uses exactly one draw.
// Used from milestone 2 for "this happens with probability p".
[[nodiscard]] inline double uniform01(Rng& rng) {
    // A double has 53 bits of precision. Keep the top 53 random bits and
    // scale by 2^-53 (written 0x1.0p-53, a hexadecimal floating literal),
    // so every result is exact and the value can never reach 1.0.
    constexpr int kDiscardedBits = 64 - 53;
    constexpr double kTwoToMinus53 = 0x1.0p-53;
    return static_cast<double>(rng.next() >> kDiscardedBits) * kTwoToMinus53;
}

} // namespace gecko
