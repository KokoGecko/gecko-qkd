// statistics.hpp — test helper for "is this count plausibly random?"
//
// Random tests can't check an exact number, so we check that a count is
// within 5 standard deviations of what theory predicts. For n trials with
// success probability p, the expected count is n*p and the standard
// deviation is sqrt(n*p*(1-p)). A correct program lands outside ±5σ about
// once in 1.7 million runs, and the seeds are fixed anyway, so these tests
// never flicker. A wrong program (say, p = 0.6 instead of 0.5) fails by a mile.
#pragma once

#include <cmath>
#include <cstddef>

namespace gecko::test {

// True if `observed` successes out of `trials` is consistent with
// success probability `p`. Zero trials proves nothing, so it returns false.
inline bool within_five_sigma(std::size_t observed, std::size_t trials, double p) {
    if (trials == 0) {
        return false;
    }
    constexpr double kSigmas = 5.0;
    const double n = static_cast<double>(trials);
    const double expected = n * p;
    const double sigma = std::sqrt(n * p * (1.0 - p));
    return std::abs(static_cast<double>(observed) - expected) <= kSigmas * sigma;
}

} // namespace gecko::test
