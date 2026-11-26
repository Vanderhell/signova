# ESP32-S3 device results: `rm_ac_peak_q15_experiment`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The sketch calls the isolated experiment. An independent Python `Fraction` oracle computes the exact block mean and maximum absolute deviation, then applies nearest-even integer rounding.
- Each run exhausts all 3,905 vectors of lengths 1–5 over `[-2,2]`, tests biased/DC cases, int16 endpoints, maximum-length blocks, all-zero and invalid pointer/count cases, and checks 20,000 seeded full-width windows of lengths 1–256.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 23,918 | 0 | 18.45106 µs | 13,693 |
| 2 | 23,918 | 0 | 18.43885 µs | 13,496 |
| 3 | 23,918 | 0 | 18.40443 µs | 13,779 |
| Total | 71,754 | 0 | — | — |

All returned Q15 peak codes, nearest-even ties, invalid statuses, and unchanged sentinels matched. Maximum observed cycles are measurements, not a formal WCET bound.

## Footprint

Complete Arduino serial harness: 278,719 bytes flash and 21,436 bytes global RAM, including runtime and USB serial code. Candidate host `-Os` evidence reports 144 bytes text and 24 bytes stack; the harness footprint is not candidate-only.

## Purpose and category

Category: short-window AC signal diagnostics. Computes peak absolute deviation from the exact block mean, removing constant DC offset, and returns nearest-even integer Q15 codes.

## Limitations

Accepts only 1–256 int16 samples; two full passes are performed. Runtime scales with block length and measured maximum-size ESP32 call cost is materially higher than simple peak/RMS helpers. Use floating point where an efficient FPU and looser reproducibility needs make it preferable. This metric is sensitive to single-sample glitches and does not filter or calibrate the sensor. Timing is not WCET.
