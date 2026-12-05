#include <doctest/doctest.h>

#include <cstddef>

#include "gecko/alice.hpp"
#include "printers.hpp"

TEST_CASE("Alice prepares exactly N bits and N bases") {
    gecko::Rng rng{3};
    const gecko::Alice alice{500, rng};
    CHECK(alice.bits().size() == 500);
    CHECK(alice.bases().size() == 500);
    CHECK(alice.send().size() == 500);
}

TEST_CASE("Alice can prepare zero photons") {
    gecko::Rng rng{3};
    const gecko::Alice alice{0, rng};
    CHECK(alice.bits().empty());
    CHECK(alice.send().empty());
}

TEST_CASE("Alice's bits are only ever 0 or 1") {
    gecko::Rng rng{5};
    const gecko::Alice alice{1000, rng};
    for (const gecko::Bit bit : alice.bits()) {
        REQUIRE((bit == 0 || bit == 1));
    }
}

TEST_CASE("same seed, same Alice") {
    gecko::Rng first{42};
    gecko::Rng second{42};
    const gecko::Alice a{1000, first};
    const gecko::Alice b{1000, second};
    CHECK(a.bits() == b.bits());
    CHECK(a.bases() == b.bases());
}
