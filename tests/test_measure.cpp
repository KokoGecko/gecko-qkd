// YOUR TURN exercise 1: these tests fail until Photon::measure() works.
#include <doctest/doctest.h>

#include <array>
#include <cstddef>

#include "gecko/alice.hpp"
#include "gecko/photon.hpp"
#include "statistics.hpp"

using gecko::Basis;
using gecko::Photon;

namespace {
// The other basis: Z <-> X.
Basis other(Basis basis) {
    return basis == Basis::Z ? Basis::X : Basis::Z;
}

// Every way to prepare a photon: {0,Z}, {1,Z}, {0,X}, {1,X}.
struct Preparation {
    gecko::Bit bit;
    Basis basis;
};
constexpr std::array<Preparation, 4> kAllPreparations{{
    {0, Basis::Z},
    {1, Basis::Z},
    {0, Basis::X},
    {1, Basis::X},
}};
} // namespace

TEST_CASE("measuring in the SAME basis always reads the encoded bit") {
    gecko::Rng rng{11};
    // Repeat many times: a measure() that is "sometimes random" must fail.
    for (int repeat = 0; repeat < 1000; ++repeat) {
        for (const Preparation& prep : kAllPreparations) {
            Photon photon{prep.bit, prep.basis};
            REQUIRE(photon.measure(prep.basis, rng) == prep.bit);
        }
    }
}

TEST_CASE("measuring in the WRONG basis gives 0 or 1 with probability 1/2") {
    gecko::Rng rng{12};
    constexpr std::size_t kTrials = 50'000;
    for (const Preparation& prep : kAllPreparations) {
        // CAPTURE: if a check below fails, doctest also prints these values.
        CAPTURE(prep.bit);
        CAPTURE(gecko::to_symbol(prep.basis));
        std::size_t ones = 0;
        for (std::size_t i = 0; i < kTrials; ++i) {
            Photon photon{prep.bit, prep.basis};
            const gecko::Bit bit = photon.measure(other(prep.basis), rng);
            REQUIRE((bit == 0 || bit == 1));
            ones += bit;
        }
        CHECK(gecko::test::within_five_sigma(ones, kTrials, 0.5));
    }
}

TEST_CASE("measurement disturbs the photon (collapse)") {
    gecko::Rng rng{13};
    constexpr std::size_t kTrials = 50'000;

    // SUBCASEs: doctest runs the TEST_CASE once per SUBCASE, so each one
    // starts fresh and is reported separately if it fails.
    SUBCASE("measuring the same basis again repeats the first answer") {
        for (std::size_t i = 0; i < kTrials; ++i) {
            Photon photon{0, Basis::Z};
            const gecko::Bit first = photon.measure(Basis::X, rng);
            REQUIRE(photon.measure(Basis::X, rng) == first);
        }
    }
    SUBCASE("after an X measurement, the original Z bit is lost") {
        // Prepared as 0 in Z. If measuring in X didn't disturb it, a Z
        // measurement afterwards would still always say 0.
        std::size_t ones = 0;
        for (std::size_t i = 0; i < kTrials; ++i) {
            Photon photon{0, Basis::Z};
            (void)photon.measure(Basis::X, rng);
            ones += photon.measure(Basis::Z, rng);
        }
        CHECK(gecko::test::within_five_sigma(ones, kTrials, 0.5));
    }
}

TEST_CASE("randomness rule: same basis uses no draws, wrong basis uses exactly one") {
    // Two generators with the same seed stay in step only if measure()
    // consumed exactly the number of draws the spec in photon.hpp says.
    gecko::Rng used{14};
    gecko::Rng reference{14};

    Photon same{1, Basis::X};
    (void)same.measure(Basis::X, used); // no draws
    CHECK(used.next() == reference.next());

    Photon wrong{1, Basis::X};
    (void)wrong.measure(Basis::Z, used); // exactly one draw
    (void)reference.next();
    CHECK(used.next() == reference.next());
}

// Alice's photons are only readable by measuring them, so this check of
// Alice::send() lives here with the measure() tests.
TEST_CASE("photon i, measured in Alice's basis i, gives Alice's bit i") {
    gecko::Rng rng{4};
    const gecko::Alice alice{200, rng};
    auto photons = alice.send();
    REQUIRE(photons.size() == 200);
    for (std::size_t i = 0; i < photons.size(); ++i) {
        CHECK(photons[i].measure(alice.bases()[i], rng) == alice.bits()[i]);
    }
}
