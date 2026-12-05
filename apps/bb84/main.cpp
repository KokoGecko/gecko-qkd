// bb84 — milestone 1 demo: Alice sends, Bob measures, they sift.
// No Eve and no noise yet, so the sifted keys must match exactly.
// Command-line options (--n, --seed, ...) arrive in milestone 3.

#include <cstddef>
#include <exception>
#include <iostream>

#include "gecko/alice.hpp"
#include "gecko/bob.hpp"
#include "gecko/random.hpp"
#include "gecko/sifting.hpp"

namespace {
// An unnamed namespace makes these visible in this file only.
constexpr std::size_t kPhotonCount = 1000;
constexpr gecko::Rng::Seed kSeed = 42;
} // namespace

int main() {
    // Anything that throws (for example an unfinished YOUR TURN stub)
    // lands in the catch block and is reported, never silently ignored.
    try {
        gecko::Rng rng{kSeed};

        const gecko::Alice alice{kPhotonCount, rng};
        auto photons = alice.send(); // `auto`: the compiler fills in the type
        const gecko::Bob bob{photons, rng};

        const gecko::SiftedKeys keys =
            gecko::sift(alice.bits(), alice.bases(), bob.bits(), bob.bases());

        const bool keys_match = keys.alice_key == keys.bob_key;

        std::cout << "BB84, milestone 1 (no Eve, no noise)\n"
                  << "  photons sent   : " << kPhotonCount << '\n'
                  << "  seed           : " << kSeed << '\n'
                  << "  sifted length  : " << keys.alice_key.size() << "  (expected about "
                  << kPhotonCount / 2 << ")\n"
                  << "  keys identical : " << (keys_match ? "yes" : "NO") << '\n';

        return keys_match ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << "bb84: " << error.what() << '\n'
                  << "      (exercise checklist: docs/learning-log.md, start with exercise 1)\n";
        return 1;
    }
}
