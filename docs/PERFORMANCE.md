# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; test checks retained.
- Hardware test programs: 69/69 passed.
- Validation application image: 286,688 bytes, including ESP-IDF runtime and validation harness; this is not isolated Signova library size.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM and stack usage: NOT MEASURED.
- Main-task stack configured at 24,576 bytes; this is not measured consumption or a proven bound.
