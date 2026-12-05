#include "gecko/bob.hpp"

#include <stdexcept>

namespace gecko {

// YOUR TURN (exercise 2 of 3) ------------------------------------------
// Fill bits_ and bases_: for each photon, choose a random basis, then
// measure the photon in it (your Photon::measure from exercise 1).
// Tests: tests/test_bob.cpp
// Run:   cmake --build --preset dev
//        ctest --preset dev -R bob
//
// Hints: src/alice.cpp has the same shape. A range-based for loop
//   for (Photon& photon : photons) { ... }
// works on a span exactly like on a vector. (Why `Photon&` and not
// `const Photon&` here? Look at what measure() does to the photon.)
// Bob must NOT peek at Alice's basis: he only knows what he measures.
// Draw order is part of the spec (a test checks it): the basis first,
// then the measurement.
Bob::Bob(std::span<Photon> photons, Rng& rng) {
    (void)photons;
    (void)rng;
    throw std::logic_error("YOUR TURN: Bob's constructor is not written yet (src/bob.cpp)");
}

} // namespace gecko
