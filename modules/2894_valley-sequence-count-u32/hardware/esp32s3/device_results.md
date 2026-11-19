# ESP32-S3 device results: `rm_valley_sequence_count_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG; PSRAM initialized in OPI mode.
- Independent Python strict-neighbor enumeration checks the exact number of interior local minima, pointer validity, and failure sentinel preservation.
- Each run covers all 97,656 sequences of lengths 0 through 7 over `[-2,2]`, directed empty/short/plateau/extreme/null cases, 50,000 seeded full-width arrays of lengths 0 through 128, and a real 65,536-sample alternating array in PSRAM with 32,767 strict minima.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 147,668 | 0 | 1.57961 us | 1,544,758 |
| 2 | 147,668 | 0 | 1.58037 us | 1,506,978 |
| 3 | 147,668 | 0 | 1.56748 us | 1,508,389 |
| Total | 443,004 | 0 | - | - |

The maximum-size sequence returned exactly 32,767 strict valleys. Empty and short buffers, endpoints, equal-height plateaus, and invalid pointers matched the contract. Maximum cycle observations include interrupts and are not WCET guarantees.

## Footprint

Arduino harness image: 283,801 bytes flash and 21,916 bytes internal global RAM. The full test sequence uses 262,144 bytes external OPI PSRAM. Candidate-only host GCC `-Os` evidence is 212 bytes text and no writable data/BSS; ESP32 image includes runtime and USB.

## Embedded usefulness

Category: finite-buffer signal trough counting. Useful when firmware needs a count of strict local minima in sensor or waveform buffers without allocation. It scans the entire buffer in O(n); a streaming detector is better for incremental input, while hysteresis or threshold crossings are usually more robust when noise creates spurious extrema.
