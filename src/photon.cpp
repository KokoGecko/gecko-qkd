#include "gecko/photon.hpp"

#include <stdexcept>

namespace gecko {

// YOUR TURN (exercise 1 of 3) ------------------------------------------
// Implement the measurement rule described in photon.hpp, including the
// collapse: after measuring, the photon must be in `measurement_basis`
// holding the bit you return.
// Tests: tests/test_measure.cpp
// Run:   cmake --build --preset dev
//        ctest --preset dev -R measure
//
// Inside a member function you can use the members directly: bit_, basis_.
// Delete the `throw` line and the two (void) lines when you start.
// (void)x tells the compiler "I know x is unused for now", so the
// unfinished stub still builds without warnings.
Bit Photon::measure(Basis measurement_basis, Rng& rng) {
    (void)measurement_basis;
    (void)rng;
    throw std::logic_error("YOUR TURN: Photon::measure() is not written yet (src/photon.cpp)");
}

} // namespace gecko
