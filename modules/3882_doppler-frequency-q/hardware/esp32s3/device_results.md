# ESP32-S3 device validation — rm_doppler_frequency_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated implementation compiled and uploaded successfully. Arduino reported 278,603 bytes program storage and 21,436 bytes global/static RAM; no heap or lookup table is used.

The verifier uses Python arbitrary-precision integer arithmetic for `v_q16 * fc_kHz * 125 / (299792458 * 4096)` and independently applies signed nearest-even quotient/remainder rounding. It checks exact signed output, sign symmetry, boundary rejection, and preservation of sentinel `0x12345678` for invalid/null inputs.

## Differential test

| Run | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Every raw velocity -10,000..10,000 at carrier 100 MHz, 24 GHz, 77 GHz, and 100 GHz | 80,004 | 0 | 292.03 | 6,843 |
| Seed 0x3882ca9, directed velocity/carrier limits + 100,000 seeded full-domain tuples + null | 100,011 | 0 | 364.80 | 6,938 |
| Total | 180,015 | 0 | — | 6,938 |

All outputs matched the independent exact oracle. The reduced sweep tests positive/negative rounding and monotonicity at four carrier extremes; the seeded run samples the full raw velocity/carrier contract, with explicit outside-domain cases. At 240 MHz, means were 1.217 and 1.520 microseconds. Maximum observed cycles are samples, not a WCET guarantee.

## Embedded use

Useful for monostatic radar test vectors, expected Doppler-bin calculation, and diagnostic stimulus generation from a known signed Q16.16 radial velocity and carrier. It assumes vacuum electromagnetic speed and the stated monostatic sign convention. It does not resolve aliasing, phase ambiguity, bistatic geometry, chirp configuration, or multi-target separation. Prefer vendor DSP output when those processing steps are required; floating point may be faster on MCUs with an FPU.
