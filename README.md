# ba7lya.dsp

Digital signal processing library. The active module is signal-feature extraction with
hash/cache support; legacy DSP sources are present in the tree but are not yet part of
the CMake target.

## Features

- 19 time-domain and spectral feature functions: peak amplitude, energy, RMS, crest/impulse/
  clearance/shape factors, skewness, kurtosis, zero-crossing rate, partial power, spectral
  peak/centroid/variance/skewness/kurtosis/rolloff/entropy/flatness.
- Hash and cache helpers for feature inputs.
- Google Benchmark benchmarks and GoogleTest tests driven by TOML fixtures.

Legacy modules (FIR/IIR filters, window functions, resampling, spectrum/spectrogram, Kalman,
and others) are retained under `src/` and `examples/` for a later cleanup.

## Requirements

- CMake 3.27 or newer, Ninja, and a C++23 compiler.
- The vcpkg submodule at `thirdparty/vcpkg`; dependencies are declared in `vcpkg.json`.
- Windows builds are verified with MSVC 2026 (v145); presets for MSVC 2022 and Linux
  GCC/Clang are also provided.

## Build and test

Presets are the supported entry point. They use Ninja Multi-Config and install vcpkg
dependencies into `build/<preset>/vcpkg_installed`:

```powershell
cmake --preset win-msvc-2026-x64
cmake --build --preset win-msvc-2026-x64-dbg
ctest --preset win-msvc-2026-x64-test --output-on-failure
```

Run the ASan configuration with:

```powershell
cmake --preset win-msvc-2026-x64-asan
cmake --build --preset win-msvc-2026-x64-dbg-asan
ctest --preset win-msvc-2026-x64-asan-test --output-on-failure
```

Presets set `VCPKG_MANIFEST_FEATURES=test;benchmark`, so the tests, benchmarks and
example are enabled by the `test` and `benchmark` vcpkg features. To configure manually,
pass the option flags and manifest features explicitly.

A library-only build (no tests, benchmarks or example) can be done with:

```powershell
cmake -S . -B build/feature-smoke -G Ninja `
  -DCMAKE_TOOLCHAIN_FILE=thirdparty/vcpkg/scripts/buildsystems/vcpkg.cmake `
  -DVCPKG_TARGET_TRIPLET=x64-windows `
  -Ddsp_BUILD_TEST=OFF -Ddsp_BUILD_BENCHMARK=OFF -Ddsp_BUILD_EXAMPLE=OFF
cmake --build build/feature-smoke --target dsp
```

## Install and consume

```powershell
cmake --install build/win-msvc-2026-x64 --config Debug --prefix build/install
```

```cmake
find_package(dsp CONFIG REQUIRED)
target_link_libraries(app PRIVATE ba7lya::dsp)
```

```cpp
#include <ba7lya/dsp/features.hxx>
```

The installed target propagates the C++ standard and the static/shared export
definitions; consumers only need to link `ba7lya::dsp`.

## Repository layout

| Path | Purpose |
| --- | --- |
| `include/` | Public headers (`common.hxx`, `features.hxx`, `config.hxx.in`) |
| `src/` | Implementation (`common.cxx`, `features.cxx`) plus legacy modules |
| `tests/ut/` | Unit tests without I/O (`test_common`, `test_config`) |
| `tests/integration/` | TOML-driven feature tests and fixtures under `data/` |
| `tests/` | Legacy IT++ tests and reference data retained for later archive |
| `benchmark/` | Google Benchmark benchmarks |
| `examples/` | Example programs; the feature example is built when `dsp_BUILD_EXAMPLE=ON` |
| `cmake/` | Installed package config template |
| `doc/`, `uml/` | Design notes and diagrams (partly legacy) |

## License

No license has been selected yet; a `LICENSE` file is not present. Do not redistribute
until the license and third-party provenance are resolved.
