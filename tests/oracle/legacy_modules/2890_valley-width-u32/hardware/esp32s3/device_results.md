# ESP32-S3 device results: `rm_valley_width_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36. Firmware built with `PSRAM=opi` and allocated a full 65,536-sample test array in external PSRAM.
- Independent Python `Fraction` oracle computes the bounded upper contour, half-prominence height, crossing interpolation, and separately nearest-even rounded Q16.16 crossing positions. Invalid arguments and non-strict minima must preserve the sentinel.
- Each run includes exhaustive length-3 to length-6 signals over `[-2,2]` for every strict valley and radius; directed signed endpoint, contour, radius, and invalid cases; a real 65,536 count/maximum-radius PSRAM test; count 65,537 rejection; and 50,000 seeded full-width signals with every strict valley checked.

## Results

| Run | Valley cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 363,102 | 0 | 3.24592 us | 1,948,261 |
| 2 | 363,990 | 0 | 3.24400 us | 1,947,417 |
| 3 | 362,400 | 0 | 3.24187 us | 1,948,194 |
| Total | 1,089,492 | 0 | - | - |

A maximum-count trough in an otherwise zeroed array returns exactly one sample interval (65,536 Q16.16 units). Cycle maxima are the observed full-radius scan cost, include interrupt variation, and are not formal WCET bounds.

## Footprint

Arduino harness image: 284,341 bytes flash and 21,916 bytes internal global RAM, including runtime/USB. The test-only full-size sample buffer uses 262,144 bytes external OPI PSRAM. Candidate-only host GCC `-Os` evidence is 572 bytes text, zero writable data/BSS; this is not candidate-only MCU cost.

## Embedded usefulness

Category: waveform trough morphology / event width. Useful when firmware needs half-prominence width of a known strict local minimum with bounded, fixed-point interpolation. The full accepted 65,536-sample domain requires external RAM on this board and a maximal scan took about 1.95 million observed cycles. Simpler threshold crossings or local duration checks cost less when contour width is unnecessary; offline signal tools offer broader unbounded analysis.
