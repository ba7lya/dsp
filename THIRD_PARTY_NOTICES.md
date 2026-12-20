# Third-party notices and legacy material

The active `dsp` library (the feature module, its tests, benchmarks and build scripts) is
licensed under GPL-3.0-or-later; see [`LICENSE`](LICENSE).

The following material is retained in the tree as unbuilt legacy code. It keeps its own
upstream terms; it is not part of the installed `dsp` target and is not relicensed by the
project license. The legacy cleanup tracked separately must restore complete upstream
notices and license files before any of it is reused or distributed. Legacy C++ class and
function identifiers were renamed to snake_case for repository consistency; this changes
identifiers only, not upstream copyright or license terms. Legacy comments and prose may
still use the old identifiers.

| Material | Location | Upstream terms |
| --- | --- | --- |
| IT++-derived code | `src/comm`, `src/protocol`, `src/srccode`, `src/modulator`, `src/signal`, `src/mog`, `src/parser`, and related modules | IT++ is distributed under GPLv3. Several files currently carry rewritten headers and must regain their upstream notices during cleanup. |
| Aquila DSP library | `src/aquila` | MIT/X11; some headers retain the Aquila notice, and `src/aquila/README.md` links the upstream project. |
| iir1 | `src/filter/iir` | MIT; upstream project <https://github.com/berndporr/iir1>. The bundled README links upstream; headers require notice restoration during cleanup. |
| SimpleDSP | `doc/simple_dsp`, `tests/filter` | Upstream project terms are not bundled locally; licensing must be confirmed before reuse. |

The active feature module was historically configured under the name OpenAE
(`openaeConfig.cmake.in` / `OPENAE_EXPORT`). That code is copyright BA7LYA and is licensed
with the project under GPL-3.0-or-later; the historical name no longer appears in the
active build.

No legacy material listed above is built by the current CMake target, tests, benchmarks or
CI matrix.
