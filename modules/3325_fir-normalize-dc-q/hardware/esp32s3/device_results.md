# ESP32-S3 device validation

## Target and firmware

- ESP32-S3 v0.2 at 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 core 3.3.10; production normalizer and its DC-gain dependency linked into the harness.
- Build report: 278,939 bytes program storage and 21,436 bytes global RAM. Harness supports up to 32 taps; production normalizer is stateless and allocation-free.

## Workload and oracle

Three deterministic runs (0x3325c0de–0x3325c0e0), 133,170 cases each (399,510 total). Each run checks every nonzero-sum tap vector of lengths 1–5 over `[-3,3]` at Q0 through Q6, directed positive/negative nearest-even ties, symmetry-preserving in-place normalization, zero sum, Q31 output overflow, invalid scale, null input/output, zero count, and 8,000 seeded full-width arrays of lengths 1–16 with both separate and exact-alias output.

The Python oracle uses `fractions.Fraction` and exact nearest-even rounding per tap. It checks full-array transactionality: rejected separate-output calls preserve the sentinel, and rejected in-place calls preserve the original coefficients. Every output/status matched on-device; zero mismatches.

Mean call cost was 3,060.33–3,073.35 cycles (12.75–12.81 us at 240 MHz); maximum observed cost was 18,932 cycles (78.88 us). Timing surrounds the full API only; serial transfer and exact host reference work are excluded.

## Result

The target run validates exact rational normalization, in-place support, and failure atomicity for tested cases. Runtime includes multiple 64-bit divisions per tap and scales linearly; applications should normalize offline when runtime coefficient updates are unnecessary. Results are target-specific, not a general WCET guarantee.
