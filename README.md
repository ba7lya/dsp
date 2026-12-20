# ba7lya.dsp

[![ci](https://github.com/ba7lya/dsp/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/ba7lya/dsp/actions/workflows/ci.yml)
[![license](https://img.shields.io/badge/license-GPL--3.0--or--later-blue.svg)](LICENSE)

Digital signal processing library. The active module is signal-feature extraction with
hash/cache support; legacy DSP sources remain in the tree but are not built, tested or
installed.

## Features

- 19 time-domain and spectral feature functions in `ba7lya::dsp`: peak amplitude, energy,
  RMS, crest/impulse/clearance/shape factors, skewness, kurtosis, zero-crossing rate,
  partial power, spectral peak/centroid/variance/skewness/kurtosis/rolloff/entropy/flatness.
- `feature_input` (sampling rate, time-domain and spectrum spans, optional fingerprint) and
  `environment` (logger, PMR memory resource, optional cache) execution context.
- Opaque cache with `make_cache()` / `cached()` and xxHash-backed hashing.
- Google Benchmark benchmarks, a buildable feature example, and GoogleTest tests (unit
  tests plus TOML-driven integration tests).

Legacy modules (FIR/IIR filters, window functions, resampling, spectrum/spectrogram, Kalman,
and others) are under `src/` and archived examples are under `examples/legacy/`. They are
tracked for later cleanup; see [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).

## Requirements

- CMake 3.27 or newer, Ninja, and a C++23 compiler.
- The vcpkg manifest at [`vcpkg.json`](vcpkg.json); CI clones vcpkg, while local builds use
  the submodule at `thirdparty/vcpkg`.
- Supported compiler majors: Windows MSVC 2022 (v143) and 2026 (v145); Linux GCC 14, 15, 16
  and Clang 21, 22, 23. Windows 2019 is omitted because the library requires C++23.

## Build and test

Presets are the supported entry point. They use Ninja Multi-Config, install vcpkg
dependencies into `build/<preset>/vcpkg_installed`, and enable the optional trees through
`VCPKG_MANIFEST_FEATURES=test;benchmark`. Every versioned compiler/architecture has its own
preset, for example:

```powershell
cmake --preset win-msvc-2026-x64
cmake --build --preset win-msvc-2026-x64-dbg
cmake --build --preset win-msvc-2026-x64-rel
ctest --preset win-msvc-2026-x64-test -C Debug --output-on-failure
ctest --preset win-msvc-2026-x64-test -C Release --output-on-failure
```

Linux examples are `linux-clang-23-x64` and `linux-gcc-16-x64`; both `x64` and `x86` build
presets exist. Sanitizer presets add `-asan`, `-tsan` (64-bit only) or `-ubsan`; MSVC
supports ASan only. For example:

```powershell
cmake --preset win-msvc-2026-x64-asan
cmake --build --preset win-msvc-2026-x64-dbg-asan
ctest --preset win-msvc-2026-x64-asan-test -C Debug --output-on-failure
```

The presets pass `-Ddsp_BUILD_TEST=ON -Ddsp_BUILD_BENCHMARK=ON -Ddsp_BUILD_EXAMPLE=ON`
and `-DVCPKG_MANIFEST_FEATURES=test;benchmark`. A library-only build:

```powershell
cmake -S . -B build/feature-smoke -G Ninja `
  -DCMAKE_TOOLCHAIN_FILE=thirdparty/vcpkg/scripts/buildsystems/vcpkg.cmake `
  -DVCPKG_TARGET_TRIPLET=x64-windows `
  -Ddsp_BUILD_TEST=OFF -Ddsp_BUILD_BENCHMARK=OFF -Ddsp_BUILD_EXAMPLE=OFF
cmake --build build/feature-smoke --target dsp
```

## Install and consume

```powershell
cmake --install build/win-msvc-2026-x64 --config Release --prefix build/install
```

```cmake
find_package(dsp CONFIG REQUIRED)
target_link_libraries(app PRIVATE ba7lya::dsp)
```

```cpp
#include <ba7lya/dsp/features.hxx>
```

The installed target propagates C++23 and the static/shared export definitions; consumers
only need to link `ba7lya::dsp`. The [`cmake/consumer`](cmake/consumer) project is the
installed-consumer smoke test used by CI.

## Tests, benchmarks and examples

- [`tests/ut`](tests/ut): no-I/O unit tests for ring-buffer storage, cache, hashing,
  feature edge cases, and the generated config header.
- [`tests/integration`](tests/integration): 19 TOML-driven feature tests, parser error-path
  tests, and fixtures under `data/`.
- [`benchmarks`](benchmarks): Google Benchmark suites for feature functions and hashing.
- [`examples/features`](examples/features): the buildable feature example; all legacy
  examples are archived under [`examples/legacy`](examples/legacy).

CI (`ci.yml`) runs the versioned compiler/architecture/sanitizer matrix, formatting and
clang-tidy report jobs, the installed-consumer test, and example/benchmark smoke runs.
The lint jobs cover the active module; legacy trees are excluded until their cleanup.
A nightly canary builds the latest compiler per family against vcpkg's default branch and
reports failures as an issue; the full preset matrix runs in `ci.yml`. See
`.github/workflows/`.

## Repository layout

| Path | Purpose |
| --- | --- |
| `include/` | Public headers (`common.hxx`, `features.hxx`, `config.hxx.in`) |
| `src/` | Active feature implementation plus unbuilt legacy modules |
| `tests/ut/` | Unit tests without I/O |
| `tests/integration/` | TOML-driven feature tests and fixtures |
| `tests/` | Legacy IT++ tests and reference data retained for cleanup |
| `benchmarks/` | Google Benchmark suites |
| `examples/` | Active feature example; legacy examples under `examples/legacy/` |
| `cmake/` | Installed package config and consumer smoke test |
| `doc/`, `uml/` | Design notes, component diagram, and archived legacy UML |
| `thirdparty/` | vcpkg submodule and helper scripts |

## Documentation

- [Design notes](doc/README.md)
- [Architecture diagram](uml/README.md)
- [Third-party notices](THIRD_PARTY_NOTICES.md)

## License

GPL-3.0-or-later. See [`LICENSE`](LICENSE). Legacy third-party/derived files keep their own
upstream terms; see [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md). The active feature
code was historically configured under the OpenAE name and is licensed with this project
under GPL-3.0-or-later.
