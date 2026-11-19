# ESP32-S3 validation: `rm_frequency_bin_error_q`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10; firmware calls the isolated candidate C source.
- Harness footprint: 280,687 bytes flash; 21,508 bytes globals.
- Three repeated serial-triggered executions on the flashed board. Each compared status and signed Q16 output against an independent Python `Fraction` oracle.

## Results

| Workload per execution | Calls | Rejected | Mean all cycles | Mean successful cycles | Successful time | Max observed |
|---|---:|---:|---:|---:|---:|---:|
| `frequency=0..127`, `sample_rate=1..64`, `transform_length=0..128` exhaustive grid | 1,056,768 | 790,528 | 97.92 | 307.41 | 1.281 us | 1,600 cycles |
| 343 cross-product boundary vectors + 100,000 seeded full-width triples | 100,343 | 50,397 | 166.64 | 307.38 | 1.281 us | 1,535 cycles |

Across the three repetitions, all 3,471,333 status/output results matched. The successful-call means stayed between 307.19 and 307.42 cycles (1.2800–1.2809 us). Oracle digests were stable at `0xFE91362D` for the exhaustive grid and `0xA76E505B` for the full-width workload. Timing includes call and cycle-counter overhead, is observed latency, and is not a WCET bound. This function is stateless, so no accumulated-state test applies.

## Embedded use and cost

This predicts fractional DFT-bin placement for known tones when selecting transform lengths or checking coherent sampling in DSP calibration/diagnostics. Successful calculations take about 1.28 us on this 240 MHz ESP32-S3. The workload is suitable for setup and diagnostic code, not a tight ISR. Use the existing integer-bin helper if the signed residual is unnecessary; this candidate performs extra 64-bit quotient/remainder arithmetic. It predicts a known input's alignment and does not estimate a peak from measured spectral data.

## Verification

GCC strict C99/analyzer contract tests and 208,979 full-width C/Fraction differential cases passed. Clang-CL `/W4 /WX` and Arduino/Xtensa build/upload passed. All three board executions matched the independent Fraction oracle. ASan/UBSan remain unavailable in the MinGW environment, as recorded in the candidate result.
