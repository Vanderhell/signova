# ESP32-S3 device results: `rm_ac_form_factor_q_experiment`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated implementation is checked against an independent Python arbitrary-precision model: exact DC-deviation numerators, exact squared ratio, then `isqrt((numerator << 32) // denominator)` for Q16.16 floor.
- Each run exhausts 3,905 vectors of lengths 1–5 over `[-2,2]`, checks constant/DC-biased/endpoint/max-length and invalid cases, and tests 20,000 seeded full-width int16 blocks of lengths 1–256.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 23,916 | 0 | 30.24420 µs | 21,327 |
| 2 | 23,916 | 0 | 30.31146 µs | 19,194 |
| 3 | 23,916 | 0 | 30.31019 µs | 20,157 |
| Total | 71,748 | 0 | — | — |

All Q16.16 truncation results, constant-block rejection, and invalid pointer/count sentinels matched. Maximum observed cycles are not a formal WCET bound.

## Footprint

Complete Arduino serial harness: 278,895 bytes flash and 21,436 bytes global RAM, including runtime and USB serial support. Candidate host `-Os` figures are 272 bytes text and 40 bytes stack; the harness is not candidate-only cost.

## Purpose and category

Category: AC waveform diagnostics. Measures AC RMS amplitude divided by AC mean-absolute amplitude after subtracting the exact block mean, in Q16.16.

## Limitations

Only 1–256 int16 samples are accepted; constant windows are invalid. The implementation performs two scans, fixed fractional division steps and integer square root. At about 30 µs per ESP32 call it may be too costly for tight high-rate loops; use a specialized DSP/FPU path where appropriate. It does not remove outliers or align the capture window to waveform phase. Device samples do not exhaust all blocks; timing is not WCET.
