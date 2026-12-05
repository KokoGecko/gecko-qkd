// bob.hpp — the receiver.
//
// BB84 step 4: for every photon that arrives, Bob picks a random basis
// (he has no idea which one Alice used) and measures. About half the time
// he guesses right and reads Alice's bit exactly; otherwise he gets a
// random bit. Later he announces his bases (not his bits) for sifting.
#pragma once

#include <span>
#include <vector>

#include "gecko/basis.hpp"
#include "gecko/bit.hpp"
#include "gecko/photon.hpp"
#include "gecko/random.hpp"

namespace gecko {

class Bob {
public:
    // Measures every photon in `photons`, each in a fresh random basis.
    //
    // std::span<Photon> is a non-owning VIEW of a sequence of photons: a
    // pointer plus a length, like C's (Photon* p, size_t n) but in one
    // object that knows its own size. It is not `const` because measuring
    // disturbs each photon (see photon.hpp): after Bob, they're changed.
    Bob(std::span<Photon> photons, Rng& rng);

    [[nodiscard]] const std::vector<Bit>& bits() const noexcept { return bits_; }
    [[nodiscard]] const std::vector<Basis>& bases() const noexcept { return bases_; }

private:
    std::vector<Bit> bits_;    // what Bob measured
    std::vector<Basis> bases_; // which basis he measured each photon in
};

} // namespace gecko
