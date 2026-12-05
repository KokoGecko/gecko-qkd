# gecko-qkd

[![CI](https://github.com/KokoGecko/gecko-qkd/actions/workflows/ci.yml/badge.svg)](https://github.com/KokoGecko/gecko-qkd/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

A beginner-friendly BB84 quantum key distribution simulator in C++. Watch Alice and Bob share a secret key and catch an eavesdropper.

> **Status: milestone 1 of 7.** Alice sends, Bob measures, they sift. Eve, noise and the
> QBER check arrive in milestone 2. See [docs/learning-log.md](docs/learning-log.md).

```
  Alice ──── photons ────▶ ( Eve? ) ──── photons ────▶ Bob
    │                                                   │
    └──────── public channel: compare BASES only ───────┘
```

## What BB84 does, in five lines

1. Alice sends N photons, each a random bit encoded in a random basis: Z (`+`) or X (`x`).
2. Bob measures each one in a random basis. Right basis: he reads the bit. Wrong basis: a coin flip.
3. They publicly compare bases (never bits) and keep only the matches: about **N/2** bits.
4. They reveal a sample of those bits. An eavesdropper who measured and resent every photon
   causes about **25 %** errors there, so they'd see her and abort.
5. If the error rate is low enough, the rest of the bits are their shared secret key.

## Quick start

You need a C++20 compiler, CMake 3.25+ and Ninja. CI tests GCC, Apple Clang and MSVC on the
latest GitHub runners.

| OS | Install |
|---|---|
| Ubuntu 24.04 | `sudo apt install g++ cmake ninja-build` |
| macOS | `xcode-select --install`, then `brew install cmake ninja` |
| Windows | Visual Studio 2022+ (or Build Tools) with *Desktop development with C++* and *C++ CMake tools for Windows* |

```sh
git clone https://github.com/KokoGecko/gecko-qkd.git
cd gecko-qkd
cmake --preset dev              # configure (downloads doctest for the tests)
cmake --build --preset dev      # compile
ctest --preset dev -L core      # run the finished tests: expect "100% tests passed"
```

**Windows:** run these from the *x64 Native Tools Command Prompt for VS* so CMake finds the
64-bit compiler, and clone to a short path such as `D:\gecko-qkd` (MSVC dislikes very long
paths). Opening the folder in Visual Studio or VS Code also picks up the presets.

## Learn C++ with this repo

Each milestone leaves a few `// YOUR TURN` exercises in `src/`, each with tests that fail until
it's solved. Exercise checklists live in [docs/learning-log.md](docs/learning-log.md).
To get the exercises unsolved, check out the milestone's start tag, e.g. `git checkout m1-start`.

```sh
cmake --build --preset dev        # always rebuild after editing: ctest doesn't compile
ctest --preset dev -L your-turn   # just the exercises
```

Then run the demo: `./build/dev/apps/bb84` (Windows: `build\dev\apps\bb84.exe`). Until the
exercises are solved it stops with a `YOUR TURN` message telling you which file to open.

On Linux/macOS, `cmake --preset asan` (then the same build/test commands with `asan`) builds
with AddressSanitizer, which turns silent out-of-bounds bugs into loud failures.

**CI badge:** green means the finished code passes on all three operating systems. Exercise
tests run too, but they are allowed to fail while you're working on them.

## Layout

```
include/gecko/   public headers, one concept per file (basis, photon, alice, bob, sifting...)
src/             the simulator core: standard library only, no other dependencies
apps/bb84/       the command-line program
tests/           doctest unit tests, one program per concept
docs/            the learning log
```

## Licence

[MIT](LICENSE) © KokoGecko
