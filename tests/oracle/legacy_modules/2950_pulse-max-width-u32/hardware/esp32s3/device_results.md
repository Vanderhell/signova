# ESP32-S3 device results: `rm_pulse_max_width_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG; OPI PSRAM initialized for the maximum-sized input fixture.
- Compared against Python's exact unsigned `max` oracle; invalid null/empty inputs must preserve the output sentinel.
- Each run covers all 5,460 arrays of lengths 1 through 6 over `[0,3]`, directed zero/UINT32_MAX/duplicate/null/empty cases, 50,000 seeded full-width arrays of lengths 1 through 128, and a real 65,536-element PSRAM array with its unique UINT32_MAX value at the midpoint.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 55,472 | 0 | 2.76157 us | 1,393,237 |
| 2 | 55,472 | 0 | 2.76159 us | 1,334,203 |
| 3 | 55,472 | 0 | 2.76332 us | 1,335,088 |
| Total | 166,416 | 0 | - | - |

The maximum-size scan returned UINT32_MAX at the inserted midpoint. Zero widths and unsigned ordering matched the oracle; null and empty calls preserved the sentinel. Maximum cycle observations include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino harness image: 283,769 bytes flash and 21,916 bytes internal global RAM, including runtime and USB; the test array occupies 262,144 bytes in external OPI PSRAM. Candidate-only GCC `-Os` object is 160 bytes text with no writable data/BSS; the ESP32 image is not candidate-only cost.

## Embedded usefulness

Category: pulse capture / maximum-width and stuck-level diagnostics. Useful when a batch of timer-captured pulse widths must be checked for the longest event or a maximum-width limit. It is O(N); update a running maximum during capture when the full buffer is not otherwise needed, or compare each pulse against a limit when only pass/fail matters.
