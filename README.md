# modelosHPV — refactored simulation core

An agent/network-based HPV transmission + vaccination microsimulation (V. Sánchez PhD
thesis, `Tesis_3.pdf`). Historically the same ~3,600-line `Problema.cpp` was copied once
per scenario folder. This refactor collapses those near-duplicates into **one simulation
core** with the scenario differences expressed as a **vaccination-policy strategy**.

## Layout

```
Biblioteca/        Shared utility lib (RNG, graph, file IO)  -> static lib "mylib"
core/              The ONE simulation                        -> static lib "hpvcore"
  Persona.{h,cpp}          network node
  Problema.{h,cpp}         network generation + infection dynamics + accounting
  VaccinationPolicy.{h,cpp} Strategy: coverage-over-time + protection duration
scenarios/         One thin executable per thesis scenario (the scenario == its policy)
  baseline/  caida/  danes/  resiliencia/
data/              Sample input (0.pro, small.pro) and Caso_*.cov coverage vectors
tests/             GoogleTest suite (run via ctest)
```

The four scenarios differ **only** in their `VaccinationPolicy`:

| Scenario   | Coverage over time                        | Protection            |
|------------|-------------------------------------------|-----------------------|
| baseline   | constant `CV`                             | permanent             |
| caida      | constant `CV`                             | lost after N months (default 360 = age 44) |
| danes      | Danish scare curve 0.8→0.1→0.7            | permanent             |
| resiliencia| monthly vector from `Caso_<n>_*.cov`      | permanent             |

## Build & test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Run a scenario

```sh
build/scenarios/baseline/hpv_baseline     data/0.pro  out.sol
build/scenarios/caida/hpv_caida           data/0.pro  out.sol [duracion_meses=360]
build/scenarios/danes/hpv_danes           data/0.pro  out.sol [boys]
build/scenarios/resiliencia/hpv_resiliencia data/0.pro out.sol [caso=2] [data_dir=data]
```

The `.sol` output format is identical across scenarios (the decline / "years-of-delay"
metrics are computed downstream, not in C++).

## Notes for maintainers

- `core/` was seeded from the original `Baseline progreso/` scenario (the canonical
  baseline) with `Resilencia/`'s error-checked `Soluciona()` folded in. The old
  per-scenario folders (`Danes/`, `Caida/`, `Resilencia/`, `MSM/`, …) have been removed;
  their behavior now lives entirely in the four `VaccinationPolicy` implementations. See
  the initial commit for the full refactor history.
- Bug fixes applied in the shared core (search `BUGFIX` in `core/Problema.cpp`): men-count
  reset per realization, per-age-group LR in infection seeding, reachable `PesoEdades`
  middle band, inclusive-`TiraRangoInt` OOB read, `existe500Error` return, `CuentaPersonas`
  hang. These change results vs. the numbers published in the thesis (intentional).
- Performance: per-turn accounting is a single O(N) pass (`Contabiliza`) instead of ~1,560
  full-population scans; `test_contabilidad.cpp` pins it to the legacy counts.
