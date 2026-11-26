# ESP32-S3 device validation

## Target and firmware

- ESP32-S3 v0.2 at 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 3.3.10; isolated candidate C implementation linked directly.
- Build report: 279,003 bytes program storage and 21,436 bytes global RAM. The function is stateless and has no heap/table use.

## Workload and oracle

Three deterministic runs (0x3344c0de–0x3344c0e0), 35,635 cases each (106,905 total). Each run exhaustively checks all numerator triples in `[-2,2]^3`, denominator pairs in `[-2,2]^2`, and Q0–Q4; directed alternating-numerator cancellation, singular Nyquist denominator, signed cases, Q31 edges, invalid scale/null output; and 20,000 seeded full-width coefficient tuples with F0–F32.

The independent Python oracle uses exact `fractions.Fraction` for `(b0-b1+b2)*2^F/(2^F-a1+a2)` and explicit nearest-even rounding. It verifies singular/invalid/range errors preserve the output sentinel. All statuses and values matched, zero mismatches.

Mean call cost was 404.97–414.50 cycles (1.69–1.73 us at 240 MHz); maximum observed was 4,280 cycles (17.83 us). Only the candidate call is timed; serial and oracle costs are excluded.

## Result

The board confirms exact signed Nyquist response rounding and full-width arithmetic for the tested cases. The primitive remains specialized: it is a narrow biquad diagnostic and shares substantial quotient machinery with the DC-gain computation. Results and timings apply only to this target/toolchain.
