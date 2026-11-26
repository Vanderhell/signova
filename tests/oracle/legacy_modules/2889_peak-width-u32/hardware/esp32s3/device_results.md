# ESP32-S3 device results: `rm_peak_width_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36. Board compiled with `PSRAM=opi`; an actual 65,536-sample test buffer was allocated in external PSRAM.
- Independent Python `Fraction` oracle reproduces bounded contour minima, the half-prominence crossing points, nearest-even rounding of each Q16.16 crossing coordinate, and final width subtraction. Invalid input and non-strict peaks must preserve the sentinel.
- Each run tests exhaustive length-3 to length-6 signals over `[-2,2]`, each strict peak and radius; directed ties/contours/endpoints/invalid cases; a true maximum accepted count of 65,536 with a full 256 KiB sample array; rejection at 65,537; and 50,000 seeded full-width signals, examining each strict peak.

## Results

| Run | Peak cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 362,896 | 0 | 3.24549 us | 1,949,077 |
| 2 | 364,020 | 0 | 3.24333 us | 1,948,251 |
| 3 | 361,926 | 0 | 3.24300 us | 1,948,107 |
| Total | 1,088,842 | 0 | - | - |

The maximum observed cycles come from the full-count, maximum-radius scan and include interrupt variation; they are not formal WCET. The short-window mean is lower than the aggregate shown because the report mean includes the one deliberately maximal scan per run.

## Footprint

Arduino harness image: 284,341 bytes flash and 21,916 bytes internal global RAM with OPI PSRAM enabled. The test harness allocates 262,144 bytes in external PSRAM for the maximum-domain buffer. Candidate-only host GCC `-Os` object is 588 bytes text with no writable data/BSS; not an MCU-only link-map measurement.

## Embedded usefulness

Category: waveform feature extraction / peak morphology. Useful when firmware needs half-prominence width for pulse characterization with bounded, integer-only interpolation and a known peak. The accepted 65,536-sample domain requires external RAM or a smaller caller-selected window on many MCUs; the full-radius case takes about 1.95 million observed cycles on this board. Prefer peak-to-peak or a threshold crossing for simpler events, and offline signal analysis for unbounded contour widths.
