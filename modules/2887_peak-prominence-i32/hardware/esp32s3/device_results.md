# ESP32-S3 device results: `rm_peak_prominence_i32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python integer contour oracle checks strict-peak validation, left/right scans, bounded radius, higher-peak stop (excluding the stopping sample), equal-height continuation, window edges, and uint32 prominence output. Invalid arguments/non-strict peaks must preserve the sentinel.
- Each run exhausts all length-3 through length-6 sequences over alphabet `[-2,2]`, testing every strict local maximum at every radius; then checks directed contour/range/invalid boundaries and 50,000 seeded full-width signals, examining every strict peak (or synthesizing one where a random signal has none).

## Results

| Run | Peak cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 362,813 | 0 | 0.66357 us | 1,670 |
| 2 | 363,608 | 0 | 0.66434 us | 1,798 |
| 3 | 363,030 | 0 | 0.66322 us | 1,669 |
| Total | 1,089,451 | 0 | - | - |

Tests include the full `INT32_MAX - INT32_MIN = UINT32_MAX` result, radius `UINT32_MAX` on short buffers, equal-height and higher-stop behavior, and invalid output preservation. Cycle maxima include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,667 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only host GCC `-Os` evidence is 328 bytes text with no writable data/BSS; it is not an ESP32-only link-map measurement.

## Embedded usefulness

Category: bounded peak detection / signal analysis. Useful when firmware has already identified a strict local maximum and needs its bounded contour prominence for pulse/sensor event qualification. Its search is capped at twice the supplied radius and needs no allocation. It is not a global prominence ranking; use a full offline signal-analysis library for unbounded topographic prominence, or a simpler peak-to-peak window statistic when contour semantics are unnecessary.
