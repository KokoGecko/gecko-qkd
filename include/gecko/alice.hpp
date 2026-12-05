// alice.hpp — the sender.
//
// BB84 step 1: Alice picks N random bits and N random bases, then encodes
// bit i in basis i as photon i. She keeps her bits and bases secret until
// sifting, when she announces ONLY the bases (never the bits).
//
// This class is a fully worked example. Read it before writing Bob: his
// class has the same shape.
#pragma once

#include <cstddef>
#include <vector>

#include "gecko/basis.hpp"
#include "gecko/bit.hpp"
#include "gecko/photon.hpp"
#include "gecko/random.hpp"

namespace gecko {

// A `class` (members private by default) because Alice has a rule to
// protect: bits_ and bases_ always have the same length. Nobody outside
// can break that, because nobody outside can touch them.
class Alice {
public:
    // Constructor: runs when an Alice is created, e.g. Alice alice{1000, rng};
    // Chooses `photon_count` random bits and bases using `rng`.
    Alice(std::size_t photon_count, Rng& rng);

    // Encodes every bit in its basis, ready to send down the channel.
    // Each call prepares fresh photons; Alice's own record never changes.
    [[nodiscard]] std::vector<Photon> send() const;

    // Read-only access to her secrets (for sifting and for tests).
    // Returning `const std::vector<...>&` hands out a view of the data
    // without copying it, and without allowing changes.
    // The `const` after () means "calling this doesn't modify Alice".
    [[nodiscard]] const std::vector<Bit>& bits() const noexcept { return bits_; }
    [[nodiscard]] const std::vector<Basis>& bases() const noexcept { return bases_; }

private:
    // Trailing underscore = "this is a member", a common convention.
    // std::vector owns its memory and frees it automatically: no new/delete.
    std::vector<Bit> bits_;
    std::vector<Basis> bases_;
};

} // namespace gecko
