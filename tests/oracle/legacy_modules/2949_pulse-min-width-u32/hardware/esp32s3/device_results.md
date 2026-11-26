# ESP32-S3 device results: `rm_pulse_min_width_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG; OPI PSRAM initialized for the maximum-sized input fixture.
- Compared with Python's exact unsigned `min` oracle. Invalid null/empty inputs must return false and preserve the output sentinel.
- Each run covers all 5,460 arrays of lengths 1 through 6 over values `[0,3]`, directed zero/UINT32_MAX/duplicate/null/empty cases, 50,000 seeded full-width arrays of lengths 1 through 128, and a real 65,536-element PSRAM array with its unique minimum at the midpoint.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 55,472 | 0 | 2.74319 us | 1,393,093 |
| 2 | 55,472 | 0 | 2.72190 us | 1,335,133 |
| 3 | 55,472 | 0 | 2.76186 us | 1,334,203 |
| Total | 166,416 | 0 | - | - |

The maximum-size scan returned zero at the inserted midpoint. Zero-width captures and UINT32_MAX were preserved and compared unsigned. Null and empty calls preserved the sentinel. Maximum cycles include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino harness image: 283,769 bytes flash and 21,916 bytes internal global RAM, including runtime and USB; the test fixture occupies 262,144 bytes in external PSRAM. Candidate-only GCC `-Os` object is 160 bytes text with no writable data/BSS. The ESP32 image is not candidate-only cost.

## Embedded usefulness

Category: pulse capture / glitch qualification. Useful when firmware collects a batch of timer-captured pulse widths and needs the shortest observed width to qualify or reject a burst. The full scan is O(N), and the 65,536-element case costs about 1.39 million observed cycles on this device. Use an incremental minimum while capturing when data need not be retained; use a threshold test when only pass/fail matters.
