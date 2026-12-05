// photon.hpp — a single photon, and what happens when you measure it.
//
// This is the CLASSICAL model (plan A): inside, a photon just remembers a
// bit and a basis. The quantum behaviour lives in measure(). In milestone 5
// the private members become a real qubit state vector, and because nobody
// outside this class can see them, the rest of the program won't change.
#pragma once

#include "gecko/basis.hpp"
#include "gecko/bit.hpp"
#include "gecko/random.hpp"

namespace gecko {

class Photon {
public:
    // Prepares a photon encoding `bit` in `basis`, e.g. Photon photon{1, Basis::X};
    // The `: bit_{bit}, ...` part is a member initialiser list: it sets the
    // members directly as the object is created.
    Photon(Bit bit, Basis basis) : bit_{bit}, basis_{basis} {}

    // Measures the photon in `measurement_basis` and returns the bit seen.
    //   - same basis as the photon is in -> that bit, always (no randomness used)
    //   - the other basis                -> 0 or 1, 50/50 (exactly one random_bit draw)
    // Measuring DISTURBS the photon: afterwards it is in `measurement_basis`
    // holding the bit you saw ("collapse"). So measuring the same basis
    // twice gives the same answer twice, but measuring X then Z is random.
    // This is why the function is not `const`: it changes the photon.
    [[nodiscard]] Bit measure(Basis measurement_basis, Rng& rng);

private:
    Bit bit_;
    Basis basis_;
};

} // namespace gecko
