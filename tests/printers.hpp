// printers.hpp — teaches doctest how to print our vectors.
//
// Without this, a failed CHECK(key_a == key_b) prints "{?} == {?}". With
// it you see the actual values, e.g. "{1, 0, 1} (size 3) == {1, 1, 1} (size 3)".
// doctest looks for a StringMaker<T> specialisation for each type it prints;
// this is a *partial* specialisation that works for any std::vector<T>.
#pragma once

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <sstream>
#include <type_traits>
#include <vector>

#include "gecko/basis.hpp"

namespace doctest {

template <typename T> struct StringMaker<std::vector<T>> {
    static String convert(const std::vector<T>& values) {
        constexpr std::size_t kMaxShown = 16; // long keys are cut short
        std::ostringstream out;
        out << '{';
        const std::size_t shown = std::min(values.size(), kMaxShown);
        for (std::size_t i = 0; i < shown; ++i) {
            if (i > 0) {
                out << ", ";
            }
            // `if constexpr` picks a branch at compile time, per type T.
            if constexpr (std::is_same_v<T, gecko::Basis>) {
                out << gecko::to_symbol(values[i]);
            } else {
                out << +values[i]; // unary + prints a uint8_t as a number
            }
        }
        if (values.size() > shown) {
            out << ", ...";
        }
        out << "} (size " << values.size() << ')';
        return String(out.str().c_str());
    }
};

} // namespace doctest
