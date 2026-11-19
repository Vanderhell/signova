# ESP32-S3 device results: `rm_peak_sequence_count_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG; PSRAM initialized in OPI mode.
- Independent Python strict-neighbor enumeration checks the exact count, null-pointer validity, and unchanged output sentinel on failure.
- Each run covers all 97,656 sequences of lengths 0 through 7 over `[-2,2]`, directed empty/short/plateau/extreme/null cases, 50,000 seeded full-width arrays of lengths 0 through 128, and a real 65,536-sample alternating array in PSRAM. The alternating pattern reaches the maximum strict interior peak count 32,767 for that size.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 147,668 | 0 | 1.57369 us | 1,543,837 |
| 2 | 147,668 | 0 | 1.56910 us | 1,508,416 |
| 3 | 147,668 | 0 | 1.57234 us | 1,509,340 |
| Total | 443,004 | 0 | - | - |

The maximum-count 65,536-sample scan returned exactly 32,767. Invalid pointer cases and empty/single/two-sample sequences matched their contract. Max cycles include interrupt variation and are not WCET guarantees.

## Footprint

Arduino harness image: 283,797 bytes flash and 21,916 bytes internal global RAM; test buffer is 262,144 bytes in external OPI PSRAM. Candidate-only host GCC `-Os` object is 212 bytes text with no writable data/BSS. The ESP32 image number includes runtime and USB harness.

## Embedded usefulness

Category: finite-buffer waveform feature counting. Useful to count strict local maxima in sensor or waveform windows without allocation or per-event storage. It scans every sample, so it is linear in window length; use a streaming detector when data arrive incrementally, or threshold/peak prominence logic when a strict-neighbor count is not the desired event definition. Noise can create many local peaks; filtering and hysteresis remain caller responsibilities.
