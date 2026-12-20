# Design notes

## Current architecture

The active library is the feature-extraction module built as the `dsp` target and exported
as `ba7lya::dsp`. It has no dependency on the legacy trees under `src/` other than the
current feature sources.

```text
include/
  common.hxx        environment, logger, log_level, opaque cache handle
  features.hxx      feature_input and the 19 feature functions
  config.hxx.in     generated version and export macros
src/
  common.cxx        cache factory and log dispatch
  cache.hxx         cache_key, ring-buffer storage, cache, cached()
  hash.hxx          xxHash-backed hash_combine and std::hash specializations
  features.cxx      feature implementations
benchmarks/
  benchmark_features.cxx, benchmark_hash.cxx
tests/
  ut/               no-I/O unit tests (common, config, hash)
  integration/      TOML-driven feature tests and fixtures
```

`feature_input` carries a sampling rate, a time-domain span, an optional one-sided spectrum,
and an optional fingerprint. Spectral features use the supplied spectrum; time-domain
features use the timeline. `environment` carries an optional logger, a PMR memory resource,
and an optional cache. `make_cache()` returns an opaque cache handle; `cached()` caches
function results keyed by the function identity and hashed arguments.

## Feature families

- Time domain: `peak_amplitude`, `energy`, `rms`, `crest_factor`, `impulse_factor`,
  `clearance_factor`, `shape_factor`, `skewness`, `kurtosis`, `zero_crossing_rate`.
- Spectral: `spectral_peak_frequency`, `spectral_centroid`, `spectral_variance`,
  `spectral_skewness`, `spectral_kurtosis`, `spectral_rolloff`, `spectral_entropy`,
  `spectral_flatness`, `partial_power`.

The current feature API and naming are aligned with the repository conventions; the
historical `features` sub-namespace is gone.

## Tests and fixtures

- Unit tests run without I/O.
- Feature tests are integration tests because they read TOML fixtures from
  `tests/integration/data/`; each fixture records inputs, parameters, and an expected result.
- Test names are snake_case and registered with CTest through GoogleTest discovery.

## Legacy material

- `examples/legacy/` contains unbuilt examples for legacy modules.
- `uml/legacy/uml.drawio` is the old industrial-monitoring architecture diagram, kept for
  historical reference; current component relationships are described in
  [`../uml/README.md`](../uml/README.md).
- Legacy source trees under `src/` (IT++-derived code, Aquila, iir1, SimpleDSP, and other
  material) are not built or installed. Their licensing and ownership are tracked
  separately from the active library.

## Build, test and install

See the root [`README.md`](../README.md). Presets configure vcpkg, Debug/Release build
presets and CTest test presets; the installed package exports `ba7lya::dsp`.
