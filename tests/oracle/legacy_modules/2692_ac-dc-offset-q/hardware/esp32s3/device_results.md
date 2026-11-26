# ESP32-S3 device results: `rm_ac_dc_offset_q15_experiment`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated C implementation is checked against Python `Fraction(sum(samples), count)` with nearest-even rounding.
- Each run exhausts all 3,905 vectors of lengths 1–5 over `[-2,2]`, tests positive/negative tie witnesses, int16 extrema, 256-sample limits and invalid null/count cases, then checks 20,000 seeded full-width int16 blocks of lengths 1–256.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 23,919 | 0 | 5.68017 µs | 6,568 |
| 2 | 23,919 | 0 | 5.70341 µs | 6,938 |
| 3 | 23,919 | 0 | 5.71051 µs | 6,941 |
| Total | 71,757 | 0 | — | — |

All signed means, tie-to-even results and invalid-input sentinels matched. Maximum observed cycles are not formal WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,663 bytes flash and 21,436 bytes global RAM, including runtime/USB serial support. Candidate host `-Os` evidence reports 128 bytes text and 8 bytes stack; harness figures are not candidate-only cost.

## Purpose and category

Category: ADC calibration / short-block DC offset estimation. Returns the scalar arithmetic mean of a signed Q15 sample block without allocating a centered output array.

## Limitations

Only 1–256 int16 values are accepted. A block must represent the intended baseline; incomplete cycles and outliers bias the estimate. Streaming drift calls for an IIR/DC blocker. Device trials sample full-width blocks rather than exhaust all blocks; timing is not WCET.
