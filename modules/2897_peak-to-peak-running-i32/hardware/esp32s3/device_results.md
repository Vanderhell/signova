# ESP32-S3 device results: `rm_peak_to_peak_running_i32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python prefix-extrema oracle checks return status, span, minimum, maximum, initialization state, failure atomicity, and span monotonicity between resets.
- Each run includes directed `INT32_MIN`/`INT32_MAX`, repeated samples, reset/shrink behavior, null state, null output, malformed initialized state, and null reset; followed by one million deterministic seeded updates with a reset every 250,000 samples. Every transition is checked on device.

## Results

| Run | Operations | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 1,000,013 | 0 | 0.18710 us | 4,612 |
| 2 | 1,000,013 | 0 | 0.19728 us | 4,614 |
| 3 | 1,000,013 | 0 | 0.18845 us | 4,613 |
| Total | 3,000,039 | 0 | - | - |

All per-prefix extrema and spans matched. The full signed range produced `UINT32_MAX`, reset restored an empty state, and invalid/null/malformed operations preserved the expected state and output. Cycle maxima include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,551 bytes flash and 21,452 bytes global RAM, including runtime/USB. The caller-owned state occupies 12 bytes on this 32-bit target. Candidate-only GCC `-Os` host object is 208 bytes text; not an ESP32 candidate-only link-map measurement.

## Embedded usefulness

Category: streaming sensor diagnostics / lifetime range. Useful when firmware needs the all-time observed span without retaining a sample buffer; it is O(1) per sample and needs 12 bytes of state. It is not a sliding-window range: extrema persist until reset. Use a ring buffer or monotonic queue when old samples must expire, or a block scan when the data are already buffered and one-off processing is sufficient.
