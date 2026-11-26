# ESP32-S3 result: rm_poly_sign_change_i32

## Status and use

**SPECIALIZED; isolated.** Category: strict sign-crossing predicate for adjacent fixed-point residual samples. Returns true only if one int32 input is negative and the other positive; zero at either endpoint is false.

## Device and differential evidence

- RoundMath ESP32-S3 Dongle v0.2 (COM36), Xtensa LX7 at 240 MHz, Arduino ESP32 core 3.3.10. Firmware compiled, flashed, and flash hash verified.
- 265,585 device results matched an independent Python relational predicate: all 65,536 pairs in [-128,127], 49 combinations of zero/INT32 extrema, and 200,000 seeded full-width pairs.
- Host test additionally passed 500,000 seeded full-width pairs. GCC strict test, Clang strict source compile, and clang-cl strict source compile passed.
- No arithmetic exists to trigger overflow or rounding edge cases. ASan/UBSan link unavailable because MinGW lacks `-lasan` and `-lubsan`.

## Measured target cost

- Harness averaged 34 cycles/iteration (~0.14 us at 240 MHz), including function, loop and volatile sink update; this tiny predicate was not isolated from harness overhead.
- Xtensa GCC `-Os`: 30 B `.text`, 0 B data/BSS; reported stack 32 B.
- Complete Arduino image: 309,840 B flash; globals 22,184 B; 352,636 B free heap at startup. Runtime and serial harness dominate these totals.
- No host benchmark claim: a single relational predicate is too small for a useful standalone timing comparison.

## Embedded usefulness

**Useful when:** a shared root-bracketing or residual-scan API needs explicit strict-crossing semantics and the caller handles exact-zero endpoints separately.

**Not useful when:** one local comparison is clearer, zero should count as a crossing, or the caller has not established continuity and an interval assumption. The predicate alone does not prove a polynomial root exists.

## Alternatives and limitations

Equivalent to two strict relational comparisons in caller code. It reports only opposite nonzero signs; exact roots at endpoints require a separate equality check. It is stateless and constant-time.
