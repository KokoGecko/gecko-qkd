// basis.hpp — the two measurement bases of BB84.
//
// Physics: a photon's polarisation can be prepared/measured in
//   Z, the rectilinear basis (+):  bit 0 = horizontal (0°),  bit 1 = vertical (90°)
//   X, the diagonal basis    (×):  bit 0 = diagonal (45°),   bit 1 = anti-diagonal (135°)
// Measuring in the SAME basis it was prepared in reads the bit perfectly.
// Measuring in the OTHER basis gives a 50/50 random result AND disturbs the
// photon, and an unknown photon can't be copied first. Together those make
// BB84 secure: an eavesdropper who guesses the wrong basis leaves errors.
#pragma once

#include <cstdint>
#include <string_view>

#include "gecko/random.hpp"

namespace gecko {

// `enum class` (a "scoped enum") instead of C's plain `enum`:
//   - you must write Basis::Z, so names can't clash with other code;
//   - it does NOT silently convert to int, so `if (basis == 1)` is a
//     compile error instead of a bug.
// `: std::uint8_t` says it is stored in one byte.
enum class Basis : std::uint8_t { Z, X };

// Short label for tables: "+" for Z, "x" for X.
// `constexpr` means it can run at compile time, `noexcept` promises it
// never throws, and std::string_view is a cheap read-only view of text
// (here, pointing at a string literal that lives forever).
[[nodiscard]] constexpr std::string_view to_symbol(Basis basis) noexcept {
    return basis == Basis::Z ? "+" : "x";
}

// Picks Z or X with probability 1/2 each.
// [[nodiscard]] makes the compiler warn if you call this and throw the
// result away, which is almost always a mistake.
[[nodiscard]] Basis random_basis(Rng& rng);

} // namespace gecko
