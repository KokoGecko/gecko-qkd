// YOUR TURN exercise 3: these tests fail until sift() works.
// The end-to-end cases also need exercises 1 and 2 (measure and Bob).
#include <doctest/doctest.h>

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "gecko/alice.hpp"
#include "gecko/bob.hpp"
#include "gecko/sifting.hpp"
#include "printers.hpp"
#include "statistics.hpp"

using gecko::Basis;
using gecko::Bit;

TEST_CASE("a small example worked by hand") {
    // position:                   0         1         2         3         4
    const std::vector<Bit> alice_bits{1, 0, 1, 1, 0};
    const std::vector<Basis> alice_bases{Basis::Z, Basis::X, Basis::X, Basis::Z, Basis::Z};
    const std::vector<Bit> bob_bits{1, 0, 0, 0, 0};
    const std::vector<Basis> bob_bases{Basis::Z, Basis::Z, Basis::X, Basis::X, Basis::Z};
    // Bases match at 0, 2 and 4 only, so those are kept.
    // Position 1: the BITS agree but the bases don't, so it is dropped.
    // Position 2: the bases agree but the bits don't (an error!), so it is
    // kept, error included. Sifting never looks at bit values.

    const gecko::SiftedKeys keys = gecko::sift(alice_bits, alice_bases, bob_bits, bob_bases);

    CHECK(keys.kept_positions == std::vector<std::size_t>{0, 2, 4});
    CHECK(keys.alice_key == std::vector<Bit>{1, 1, 0});
    CHECK(keys.bob_key == std::vector<Bit>{1, 0, 0});
}

TEST_CASE("empty input gives empty keys") {
    const std::vector<Bit> no_bits;
    const std::vector<Basis> no_bases;
    const gecko::SiftedKeys keys = gecko::sift(no_bits, no_bases, no_bits, no_bases);
    CHECK(keys.alice_key.empty());
    CHECK(keys.bob_key.empty());
    CHECK(keys.kept_positions.empty());
}

TEST_CASE("inputs of different lengths are rejected loudly") {
    const std::vector<Bit> two_bits{0, 1};
    const std::vector<Bit> three_bits{0, 1, 1};
    const std::vector<Basis> two_bases{Basis::Z, Basis::X};
    const std::vector<Basis> three_bases{Basis::Z, Basis::X, Basis::Z};

    CHECK_THROWS_AS((void)gecko::sift(three_bits, two_bases, two_bits, two_bases),
                    std::invalid_argument);
    CHECK_THROWS_AS((void)gecko::sift(two_bits, three_bases, two_bits, two_bases),
                    std::invalid_argument);
    CHECK_THROWS_AS((void)gecko::sift(two_bits, two_bases, three_bits, two_bases),
                    std::invalid_argument);
    CHECK_THROWS_AS((void)gecko::sift(two_bits, two_bases, two_bits, three_bases),
                    std::invalid_argument);
}

namespace {
// Runs Alice -> Bob -> sift with a given seed and photon count.
gecko::SiftedKeys run_protocol(std::size_t photon_count, gecko::Rng::Seed seed) {
    gecko::Rng rng{seed};
    const gecko::Alice alice{photon_count, rng};
    auto photons = alice.send();
    const gecko::Bob bob{photons, rng};
    return gecko::sift(alice.bits(), alice.bases(), bob.bits(), bob.bases());
}
} // namespace

TEST_CASE("no Eve and no noise: Alice and Bob end with identical keys (QBER = 0)") {
    const gecko::SiftedKeys keys = run_protocol(10'000, 31);
    REQUIRE_FALSE(keys.alice_key.empty());
    CHECK(keys.alice_key == keys.bob_key);
}

TEST_CASE("about N/2 photons survive sifting") {
    // Each position survives with probability 1/2 (Bob's basis matches),
    // so the sifted length is Binomial(N, 1/2): mean N/2, sd sqrt(N)/2.
    // For N = 100000 that is 50000 ± 158; we allow ±5σ.
    constexpr std::size_t kPhotons = 100'000;
    const gecko::SiftedKeys keys = run_protocol(kPhotons, 32);
    CHECK(gecko::test::within_five_sigma(keys.alice_key.size(), kPhotons, 0.5));
}

TEST_CASE("same seed, same sifted key") {
    const gecko::SiftedKeys first = run_protocol(2000, 42);
    const gecko::SiftedKeys second = run_protocol(2000, 42);
    CHECK(first.alice_key == second.alice_key);
    CHECK(first.kept_positions == second.kept_positions);
}

TEST_CASE("golden values: seed 42, 16 photons, on every platform") {
    // The exact result pins the draw order: Alice draws bit then basis per
    // photon; Bob draws his basis, then measure() draws once only when the
    // bases differ. Any other order gives a different (still random-looking)
    // key, which would break "same seed, same run" across versions.
    const gecko::SiftedKeys keys = run_protocol(16, 42);
    CHECK(keys.kept_positions == std::vector<std::size_t>{0, 3, 4, 9, 11, 12, 13, 15});
    CHECK(keys.alice_key == std::vector<Bit>{1, 1, 0, 0, 0, 0, 1, 1});
    CHECK(keys.bob_key == keys.alice_key);
}
