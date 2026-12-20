# Legacy examples

These examples belong to the legacy DSP modules (`src/fft`, `src/filter`, `src/kalman`,
`src/parser`, and others). They are **not built** by the current CMake target and are kept
only as reference material while the legacy code is assessed. They may reference missing
headers or third-party libraries and are not part of the test or CI matrix.

Active examples live in [`../features`](../features); the CMake option `dsp_BUILD_EXAMPLE`
builds only the active feature example.
