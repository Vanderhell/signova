# ESP32-S3 device validation — rm_radar_peak_interp_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated implementation compiled and uploaded successfully. Arduino reported 278,655 bytes program storage and 21,436 bytes global/static RAM; it uses no heap or tables.

The independent Python oracle computes the TI-style `(right-left)*114688/(left+center+right)` expression as an exact `Fraction` and applies signed nearest-even rounding. Each output and status is checked, including transactional preservation of sentinel `0x12345678` for null output, all-zero samples, and non-local maxima.

## Differential test

| Run set | Cases | Mismatches |
|---|---:|---:|
| Exhaustive triples with each magnitude 0..16 | 4,913 | 0 |
| Selected uint32 edge triples | 125 | 0 |
| Invalid and null-output directed cases | 3 | 0 |
| 100,000 seeded full-width local-peak triples plus neighbor-swapped symmetry partners | 200,000 | 0 |
| Total | 205,041 | 0 |

Across the combined device run, mean function execution was 348.68 cycles (~1.453 microseconds at 240 MHz); maximum observed was 4,848 cycles. This maximum is not a WCET guarantee. The seeded reversed-neighbor pairs confirmed exact sign symmetry, and all valid outputs remained bounded to ±0.875 bin.

## Embedded use

Useful in FMCW radar range-FFT processing when linear-magnitude left/center/right samples surround a local maximum and firmware needs the documented TI fractional-bin correction. It is allocation-free, bounded integer arithmetic. It is not a generic parabolic or log-magnitude fit, must not be used when the center is not a local peak, and does not handle CFAR detection, FFT windowing, phase/range ambiguity, or calibration. Use the processing SDK's fitted peak if it applies a different interpolation model.
