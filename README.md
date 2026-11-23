<p align="center"><img src="assets/banner.svg" alt="Signova — Signal processing, waveforms, filters and spectrum operations"></p>

# Signova

**Signal processing, waveforms, filters and spectrum operations.**

> **Status: imported for review; not release-ready.** Candidate assignment and current verification are provisional; see [Audit](docs/AUDIT.md).

## At a glance

- Public callable names inventoried: **80** ([API reference](docs/API_REFERENCE.md)).
- Candidate packages: **80** (`catalog/modules.csv`). Candidate count is not public API count.
- Root CTest source files: **63**; direct-call inventory **52 root / 52 module-test / 28 not located**.
- C99 static library with public headers under `include/`.
- License: Apache-2.0; copyright notice: Vanderhell.

## Build and test

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

See [API reference](docs/API_REFERENCE.md), [Testing](docs/TESTING.md), [Family guide](docs/FAMILY_GUIDE.md), [Architecture and integration](docs/ARCHITECTURE.md), [Performance](docs/PERFORMANCE.md), and [Audit](docs/AUDIT.md).

## Embedded validation

Historical COM36 ESP32-S3 project-suite marker `SIGNOVA_ALL51_PASS` covered 51 compiled root test programs on 2026-11-19. This is historical suite evidence, not current hardware verification and not individual hardware evidence for every API. Current status: **HW NOT VERIFIED** (COM36 was not present in the 2026-11-23 inventory). Per-API cycles and isolated library flash/RAM/stack measurements are **NOT MEASURED**.

## Suggested repository topics

`c99`, `embedded`, `no-os`, `primitivecore`, `vanderhell`, `signova`

## License

Apache License 2.0; see [LICENSE](LICENSE) and [NOTICE](NOTICE).
