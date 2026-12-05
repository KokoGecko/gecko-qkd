# Learning log

One entry per milestone: what was built, the C++ it introduced, and the exercises.

---

## Milestone 1: Alice, Bob and sifting (no Eve, no noise)

**Built:** CMake project, doctest tests, CI on Linux/Windows/macOS (plus a sanitizer build),
`Rng`, `Bit`, `Basis`, `Photon`, `Alice`, `Bob`, `sift()`, and a `bb84` demo that runs
N = 1000 photons with seed 42.

**Physics checked by tests**
- Measuring in the preparation basis reads the bit exactly; the other basis gives 50/50.
- Measuring disturbs the photon: measure in X, then in Z, and the original Z bit is gone.
  (This is what will expose Eve in milestone 2.)
- With no Eve and no noise, Alice's and Bob's sifted keys are identical (QBER = 0).
- Sifted length ≈ N/2: it is Binomial(N, ½), mean N/2, standard deviation √N/2.
- Same seed → identical run, on every operating system (golden-value tests pin the exact output).

### C++ you met

| Idea | Where | In one line |
|---|---|---|
| `enum class` | `basis.hpp` | A scoped enum: `Basis::Z`, never silently an `int`. |
| `using` alias | `bit.hpp` | `Bit` is another name for `std::uint8_t`. |
| `constexpr`, `noexcept`, `[[nodiscard]]` | `basis.hpp` | Compile-time-capable, never throws, don't ignore the result. |
| `class` with private members | `photon.hpp`, `alice.hpp` | Outsiders can't break the rules, or peek at a photon's basis. |
| Constructors, initialiser lists | `photon.hpp`, `alice.cpp` | `Photon(Bit b, Basis s) : bit_{b}, basis_{s} {}` |
| Member functions, `const` methods | `photon.hpp`, `alice.hpp` | `measure()` changes the photon; `bits() const` promises not to. |
| `= delete`, `explicit` | `random.hpp` | `Rng` can't be copied, and can't be created without a seed. |
| References `T&` / `const T&` | everywhere | Pass without copying; `const` means "won't change it". |
| `std::vector`, `emplace_back` | `alice.cpp` | An owning, growable array that frees itself: no `new`/`delete`. |
| `std::span` | `bob.hpp`, `sifting.hpp` | A non-owning view: pointer + length in one object. |
| Exceptions | `sifting.hpp`, stubs | Fail loudly with `throw`; `main()` catches and reports. |
| `static_assert`, `if constexpr` | `tests/` | Checks and choices made by the compiler, not at run time. |
| Explicit randomness | `random.hpp` | One seeded engine passed by reference; no hidden global state. |
| CMake targets, presets | `CMakeLists.txt` | A library, a program and tests, linked together. |

### Your turn

- [ ] **Exercise 1:** `Photon::measure()` in `src/photon.cpp`, collapse included (tests: `test_measure`)
- [ ] **Exercise 2:** `Bob`'s constructor in `src/bob.cpp` (tests: `test_bob`)
- [ ] **Exercise 3:** `sift()` in `src/sifting.cpp` (tests: `test_sifting`)

After each edit, rebuild before testing (`ctest` doesn't compile):

```sh
cmake --build --preset dev
ctest --preset dev -L your-turn
```

When all three pass, remove the `YOUR_TURN` flag from those
three lines in `tests/CMakeLists.txt`. That promotes them to `core` tests, which CI requires to
pass from then on. Then run `./build/dev/apps/bb84` and you should see `keys identical : yes`.

### What you learned
*(Write a few lines yourself when you're done: what clicked, what was confusing.)*
