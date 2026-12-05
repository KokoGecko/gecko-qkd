// YOUR TURN exercise 2: these tests fail until Bob's constructor works.
// (They also need exercise 1, because Bob measures with Photon::measure.)
#include <doctest/doctest.h>

#include <cstddef>
#include <vector>

#include "gecko/alice.hpp"
#include "gecko/bob.hpp"
#include "printers.hpp"
#include "statistics.hpp"

TEST_CASE("Bob measures every photon he receives") {
    gecko::Rng rng{21};
    const gecko::Alice alice{750, rng};
    auto photons = alice.send();
    const gecko::Bob bob{photons, rng};
    CHECK(bob.bits().size() == 750);
    CHECK(bob.bases().size() == 750);
}

TEST_CASE("Bob handles an empty channel") {
    gecko::Rng rng{22};
    std::vector<gecko::Photon> no_photons;
    const gecko::Bob bob{no_photons, rng};
    CHECK(bob.bits().empty());
    CHECK(bob.bases().empty());
}

TEST_CASE("Bob chooses his bases at random, about half Z") {
    gecko::Rng rng{23};
    constexpr std::size_t kPhotons = 100'000;
    const gecko::Alice alice{kPhotons, rng};
    auto photons = alice.send();
    const gecko::Bob bob{photons, rng};
    std::size_t z_count = 0;
    for (const gecko::Basis basis : bob.bases()) {
        z_count += (basis == gecko::Basis::Z) ? 1U : 0U;
    }
    CHECK(gecko::test::within_five_sigma(z_count, kPhotons, 0.5));
}

TEST_CASE("Bob's basis matches Alice's only about half the time (he can't peek)") {
    gecko::Rng rng{26};
    constexpr std::size_t kPhotons = 100'000;
    const gecko::Alice alice{kPhotons, rng};
    auto photons = alice.send();
    const gecko::Bob bob{photons, rng};
    std::size_t same_basis = 0;
    for (std::size_t i = 0; i < kPhotons; ++i) {
        same_basis += (bob.bases()[i] == alice.bases()[i]) ? 1U : 0U;
    }
    CHECK(gecko::test::within_five_sigma(same_basis, kPhotons, 0.5));
}

TEST_CASE("where Bob guessed Alice's basis, he reads her bit exactly") {
    gecko::Rng rng{24};
    const gecko::Alice alice{5000, rng};
    auto photons = alice.send();
    const gecko::Bob bob{photons, rng};
    for (std::size_t i = 0; i < alice.bits().size(); ++i) {
        if (bob.bases()[i] == alice.bases()[i]) {
            CHECK(bob.bits()[i] == alice.bits()[i]);
        }
    }
}

TEST_CASE("where Bob guessed wrong, he matches Alice only half the time") {
    gecko::Rng rng{25};
    const gecko::Alice alice{100'000, rng};
    auto photons = alice.send();
    const gecko::Bob bob{photons, rng};
    std::size_t wrong_basis = 0;
    std::size_t agree_anyway = 0;
    for (std::size_t i = 0; i < alice.bits().size(); ++i) {
        if (bob.bases()[i] != alice.bases()[i]) {
            ++wrong_basis;
            agree_anyway += (bob.bits()[i] == alice.bits()[i]) ? 1U : 0U;
        }
    }
    REQUIRE(wrong_basis > 0);
    CHECK(gecko::test::within_five_sigma(agree_anyway, wrong_basis, 0.5));
}

TEST_CASE("Bob's measurement leaves each photon in his basis, holding his bit") {
    // Proof that Bob really measured (and so disturbed) the photons.
    gecko::Rng rng{27};
    const gecko::Alice alice{2000, rng};
    auto photons = alice.send();
    const gecko::Bob bob{photons, rng};
    for (std::size_t i = 0; i < photons.size(); ++i) {
        CHECK(photons[i].measure(bob.bases()[i], rng) == bob.bits()[i]);
    }
}

TEST_CASE("same seed, same Bob") {
    gecko::Rng first{42};
    gecko::Rng second{42};
    const gecko::Alice alice_a{1000, first};
    const gecko::Alice alice_b{1000, second};
    auto photons_a = alice_a.send();
    auto photons_b = alice_b.send();
    const gecko::Bob bob_a{photons_a, first};
    const gecko::Bob bob_b{photons_b, second};
    CHECK(bob_a.bits() == bob_b.bits());
    CHECK(bob_a.bases() == bob_b.bases());
}
