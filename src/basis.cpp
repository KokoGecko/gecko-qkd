#include "gecko/basis.hpp"

namespace gecko {

Basis random_basis(Rng& rng) {
    // Reuse the fair coin: 0 -> Z, 1 -> X.
    return random_bit(rng) == 0 ? Basis::Z : Basis::X;
}

} // namespace gecko
