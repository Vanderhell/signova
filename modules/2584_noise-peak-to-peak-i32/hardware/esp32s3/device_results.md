# ESP32-S3 device results: `rm_pcm_peak_to_peak_i32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The sketch calls the integrated production C source. Python arbitrary-precision `max(samples)-min(samples)` is the independent oracle. Invalid empty input, null sample pointer, and null result pointer must fail while preserving the output sentinel.
- Each run exhausts all 3,905 sample vectors of lengths 1–5 over `[-2,2]`, covers `INT32_MIN`/`INT32_MAX` endpoint combinations and invalid pointer/count cases, and adds 20,000 seeded full-width blocks of lengths 1–64.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 23,916 | 0 | 1.61920 µs | 5,189 |
| 2 | 23,916 | 0 | 1.59537 µs | 4,634 |
| 3 | 23,916 | 0 | 1.60342 µs | 4,724 |
| Total | 71,748 | 0 | — | — |

All spans, return statuses, and failure sentinels matched. The mean covers varied block lengths; maximum observed cycles are not a formal WCET bound.

## Footprint

Complete Arduino serial harness: 278,479 bytes flash and 21,436 bytes global RAM, including Arduino runtime and USB serial test code; not candidate-only cost.

## Purpose and category

Category: PCM/sensor block diagnostics. Computes the exact peak-to-peak excursion (`maximum - minimum`) of a nonempty signed int32 sample block in one pass.

## Limitations

This is raw range, not RMS, peak absolute amplitude, robust noise estimation, or a rolling window. It is O(N), so execution scales with block length. Device sampling covers full-width values in bounded blocks but not every possible block sequence; timing is not WCET.
