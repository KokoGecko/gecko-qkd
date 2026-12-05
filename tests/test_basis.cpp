#include <doctest/doctest.h>

#include <cstddef>

#include "gecko/basis.hpp"
#include "statistics.hpp"

TEST_CASE("each basis has its textbook symbol") {
    CHECK(gecko::to_symbol(gecko::Basis::Z) == "+");
    CHECK(gecko::to_symbol(gecko::Basis::X) == "x");
}

TEST_CASE("random_basis picks Z and X about equally often") {
    gecko::Rng rng{7};
    constexpr std::size_t kTrials = 100'000;
    std::size_t z_count = 0;
    for (std::size_t i = 0; i < kTrials; ++i) {
        if (gecko::random_basis(rng) == gecko::Basis::Z) {
            ++z_count;
        }
    }
    CHECK(gecko::test::within_five_sigma(z_count, kTrials, 0.5));
}
