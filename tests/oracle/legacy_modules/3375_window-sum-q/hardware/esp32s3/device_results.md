# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; `arduino-cli compile --fqbn esp32:esp32:esp32s3` passed.
- Arduino CLI reports 278,655 B program storage and 21,436 B global RAM.
- Firmware upload completed and esptool verified the flashed image.

## Differential runs

Exact output was compared with Python's arbitrary-precision integer sum.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3375c0de` | 23,916 | 0 | 400.46 | 3,635 |
| `0x3375c0df` | 23,916 | 0 | 398.71 | 3,648 |
| `0x3375c0e0` | 23,916 | 0 | 399.71 | 2,888 |

Total: 71,748 calls, zero mismatches. Each run checks 3,905 exhaustive vectors of lengths 1–5 over `[-2,2]`, empty and singleton vectors, INT32 endpoints and mixed-sign extremes, null input/output cases with transactional sentinel checking, and 20,000 seeded full-width arrays of lengths 1–64. Mean cost is 1.66–1.67 us per array at 240 MHz. Maximum observations may include interrupts and are not WCET guarantees. The primitive is stateless; a long-run state test does not apply.

## Embedded use and conclusion

The ESP32-S3 results verify exact signed accumulation and invalid-call behavior for realistic coefficient-vector sizes. Cost is linear in count. The candidate remains `SPECIALIZED` for window/DSP coefficient analysis; callers with one-off use may prefer a local int64 loop, while normalization and division remain the caller's separate responsibility.
