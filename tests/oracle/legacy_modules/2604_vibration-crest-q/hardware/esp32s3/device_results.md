# ESP32-S3 device results: `rm_vibration_crest_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated C implementation is compared with an independent Python arbitrary-precision oracle. Python computes `isqrt((peak² * count * 2^32) // sum_squares)`, which is the exact floor Q16.16 crest factor.
- Each run exhausts all 3,905 vectors of lengths 1–5 over `[-2,2]`, tests endpoint/flat/peak-only blocks and invalid pointer/count/all-zero cases, and checks 20,000 seeded full-width int16 blocks of lengths 1–64.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 23,919 | 0 | 6.08542 µs | 6,932 |
| 2 | 23,919 | 0 | 6.08516 µs | 6,619 |
| 3 | 23,919 | 0 | 6.07278 µs | 6,440 |
| Total | 71,757 | 0 | — | — |

All exact Q16.16 results, all-zero rejection, and transactional invalid-input sentinels matched. Maximum observations are not formal WCET bounds.

## Footprint

Complete Arduino serial harness: 278,711 bytes flash and 21,436 bytes global RAM, including runtime/USB serial support. Candidate host evidence separately records 448 bytes `-Os` text and 64 bytes static stack; ESP32 harness size is not candidate-only cost.

## Purpose and category

Category: vibration and signal diagnostics. Computes the ratio of peak absolute sample magnitude to RMS magnitude for a short int16 window, in deterministic Q16.16.

## Limitations

Only 1–64 samples are accepted and all-zero windows fail. The two-limb integer multiplies and bounded binary search cost more than simple peak/RMS metrics; measured ESP32 call time is about 6.08 µs per window. Floating-point DSP may be preferable with an efficient FPU and relaxed reproducibility needs. Device trials sample full-width windows but do not exhaust all possible blocks; timing is not WCET.
