// sifting.hpp — BB84 step 5: throw away the positions where the bases differ.
//
// After Bob has measured, Alice and Bob talk over an ordinary public
// channel (anyone may listen) and compare their BASES, never their bits.
// Where the bases match, Bob's bit should equal Alice's; where they
// differ, his bit was a coin flip and is useless, so both discard it.
// Bob guesses the right basis half the time, so about N/2 bits survive
// (expected value N/2, standard deviation sqrt(N)/2).
#pragma once

#include <cstddef>
#include <span>
#include <vector>

#include "gecko/basis.hpp"
#include "gecko/bit.hpp"

namespace gecko {

// What survives sifting. With no Eve and no noise, alice_key == bob_key.
struct SiftedKeys {
    std::vector<Bit> alice_key;
    std::vector<Bit> bob_key;
    // Indices (into the original N photons) that were kept, in order.
    // The verbose table in milestone 3 uses these to show what was dropped.
    std::vector<std::size_t> kept_positions;
};

// Keeps position i only when alice_bases[i] == bob_bases[i]. It never
// looks at the bit values: errors must survive sifting so that the QBER
// check (milestone 2) can find them.
// Throws std::invalid_argument if the four inputs don't all have the same
// length: that would be a programming error, and failing loudly beats
// silently producing a wrong key.
[[nodiscard]] SiftedKeys sift(std::span<const Bit> alice_bits,
                              std::span<const Basis> alice_bases,
                              std::span<const Bit> bob_bits,
                              std::span<const Basis> bob_bases);

} // namespace gecko
