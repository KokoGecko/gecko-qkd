// bit.hpp — a classical bit, the thing the final key is made of.
#pragma once

#include <cstdint>

namespace gecko {

// Always 0 or 1. We use a small unsigned integer rather than `bool`
// because std::vector<bool> is a strange special case in C++ (it packs
// bits and does not behave like a normal vector).
//
// Trap: std::uint8_t is a character type to iostreams, so
// `std::cout << bit` prints an invisible control character, not "0"/"1".
// Print with to_char(bit) instead.
using Bit = std::uint8_t;

[[nodiscard]] constexpr char to_char(Bit bit) noexcept {
    return bit == 0 ? '0' : '1';
}

} // namespace gecko
