# ESP32-S3 device results: `rm_valley_prominence_i32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python integer contour oracle checks strict local minimum, bounded left/right maxima, stopping before a strictly lower sample, equal-height continuation, edge/radius truncation, and exact uint32 output. Invalid arguments and non-strict minima must preserve the output sentinel.
- Each run exhausts all length-3 through length-6 signals over `[-2,2]`, checking every strict local minimum at every radius; it also includes directed contour and full-width boundaries plus 50,000 seeded full-width signals, checking every detected minimum.

## Results

| Run | Valley cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 362,867 | 0 | 0.66309 us | 1,643 |
| 2 | 361,918 | 0 | 0.66355 us | 2,341 |
| 3 | 363,299 | 0 | 0.66438 us | 1,676 |
| Total | 1,088,084 | 0 | - | - |

The tests cover `INT32_MAX - INT32_MIN = UINT32_MAX`, radius `UINT32_MAX` on short signals, lower-stop/equal-height semantics, invalid indexes/radius, and sentinel preservation. Cycle maxima include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,667 bytes flash and 21,436 bytes global RAM, including runtime and USB. Candidate-only host GCC `-Os` evidence is 328 bytes text with no writable data/BSS; this is not an ESP32 candidate-only link-map measurement.

## Embedded usefulness

Category: bounded trough detection / signal analysis. Useful when embedded sensor or waveform code identifies a strict local minimum and needs its bounded contour depth for event qualification. It is the order-reversed peak-prominence operation, but it is not a global contour ranking. Use a peak-to-peak window measure when only range matters, or offline signal-analysis software for unbounded prominence.
