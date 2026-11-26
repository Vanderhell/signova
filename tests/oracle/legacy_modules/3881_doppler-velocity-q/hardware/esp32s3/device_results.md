# ESP32-S3 device validation — rm_doppler_velocity_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated implementation compiled and uploaded successfully. Arduino reported 278,643 bytes program storage and 21,436 bytes global/static RAM; no heap or lookup table is used.

The independent Python verifier computes the signed monostatic equation with arbitrary-precision integers and nearest-even quotient/remainder rounding: `fd_Hz * 299,792,458 * 65,536 / (2000 * fc_kHz)`. It checks output and sign exactly, plus domain/null rejection and preservation of sentinel `0x123456789abcdef0`.

## Differential test

| Run | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Every Doppler shift -100,000..100,000 Hz at carrier 100 MHz, 24 GHz, 77 GHz, and UINT32_MAX kHz | 800,004 | 0 | 404.61 | 5,025 |
| Seed 0x3881ca9, directed sign/domain extremes + 100,000 seeded full-width carrier/shift tuples | 100,012 | 0 | 399.66 | 4,950 |
| Total | 900,016 | 0 | — | 5,025 |

All tested outputs matched the independent integer oracle exactly. The sweep verifies monotonicity and odd sign symmetry across the entire allowed Doppler interval at four widely spaced carriers; seeded tests exercise full-width carriers. At 240 MHz, means were 1.686 and 1.665 microseconds. Maximum observed cycles are samples, not a WCET guarantee.

## Embedded use

Useful in monostatic radar firmware that needs a deterministic signed radial-velocity estimate from measured Doppler shift and carrier frequency, especially when the result feeds embedded tracking/control logic. It is not a substitute for vendor processing that handles phase unwrapping, ambiguity, chirp configuration, calibration, or multi-target separation. Bistatic geometry and a receiver with the opposite sign convention require a different mapping; targets with efficient floating-point hardware may prefer the double formula.
