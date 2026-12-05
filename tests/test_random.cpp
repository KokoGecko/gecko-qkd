#include <doctest/doctest.h>

#include <cstddef>
#include <type_traits>
#include <vector>

#include "gecko/random.hpp"
#include "printers.hpp"
#include "statistics.hpp"

using gecko::Rng;

// static_assert is checked by the compiler: if Rng ever became copyable
// again, the test program wouldn't even build.
static_assert(!std::is_copy_constructible_v<Rng>, "copying an Rng would fork the stream");
static_assert(!std::is_default_constructible_v<Rng>, "every Rng must be given a seed");

TEST_CASE("random_bit only ever returns 0 or 1, about half each") {
    Rng rng{1};
    constexpr std::size_t kTrials = 100'000; // ' is a digit separator (C++14)
    std::size_t ones = 0;
    for (std::size_t i = 0; i < kTrials; ++i) {
        const gecko::Bit bit = gecko::random_bit(rng);
        REQUIRE((bit == 0 || bit == 1));
        ones += bit;
    }
    CHECK(gecko::test::within_five_sigma(ones, kTrials, 0.5));
}

TEST_CASE("uniform01 stays in [0, 1), and half the draws fall below 1/2") {
    Rng rng{2};
    constexpr std::size_t kTrials = 100'000;
    std::size_t below_half = 0;
    for (std::size_t i = 0; i < kTrials; ++i) {
        const double x = gecko::uniform01(rng);
        REQUIRE(x >= 0.0);
        REQUIRE(x < 1.0);
        below_half += (x < 0.5) ? 1U : 0U;
    }
    CHECK(gecko::test::within_five_sigma(below_half, kTrials, 0.5));
}

TEST_CASE("the same seed gives the same sequence") {
    Rng first{42};
    Rng second{42};
    for (int i = 0; i < 1000; ++i) {
        REQUIRE(first.next() == second.next());
    }
}

TEST_CASE("the engine matches the C++ standard's reference value") {
    // The standard ([rand.predef]) says the 10000th output of mt19937_64
    // with its default seed 5489 is exactly this number. If this ever
    // failed, seeds would not be reproducible across machines.
    constexpr Rng::Seed kDefaultSeed = 5489;
    Rng rng{kDefaultSeed};
    for (int i = 0; i < 9999; ++i) {
        (void)rng.next();
    }
    CHECK(rng.next() == 9981545732273789042ULL);
}

TEST_CASE("golden values: seed 42 gives these exact bits on every platform") {
    Rng rng{42};
    std::vector<gecko::Bit> bits;
    for (int i = 0; i < 16; ++i) {
        bits.push_back(gecko::random_bit(rng));
    }
    CHECK(bits == std::vector<gecko::Bit>{1, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 1, 1});
}
