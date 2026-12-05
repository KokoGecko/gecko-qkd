#include "gecko/alice.hpp"

namespace gecko {

Alice::Alice(std::size_t photon_count, Rng& rng) {
    // reserve() allocates memory once up front, instead of the vector
    // growing (and copying itself) several times as we push_back.
    bits_.reserve(photon_count);
    bases_.reserve(photon_count);

    // Draw bit then basis for each photon, in a fixed order, so a given
    // seed always produces the same Alice.
    for (std::size_t i = 0; i < photon_count; ++i) {
        bits_.push_back(random_bit(rng));
        bases_.push_back(random_basis(rng));
    }
}

std::vector<Photon> Alice::send() const {
    std::vector<Photon> photons;
    photons.reserve(bits_.size());
    for (std::size_t i = 0; i < bits_.size(); ++i) {
        // emplace_back builds the Photon in place from its constructor
        // arguments, instead of building one and then copying it in.
        photons.emplace_back(bits_[i], bases_[i]);
    }
    return photons; // returning a local vector moves it out: no copy
}

} // namespace gecko
