# ESP32-S3 device validation

## Target and firmware

- ESP32-S3 v0.2 at 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 core 3.3.10; isolated direct Nyquist implementation linked into the harness.
- Build report: 278,971 bytes program storage and 21,436 bytes global RAM. No heap, tables, or persistent state.

## Workload and oracle

Three deterministic runs (0x3355c0de–0x3355c0e0), 98,132 cases each (294,396 total). Per run: all six-coefficient combinations in `[-2,2]` at F0–F4, int32 sign-extension edges including `INT32_MIN` in alternating positions, zero `a0`, zero Nyquist denominator, Q31/output overflow, invalid F/null output, and 20,000 seeded full-width coefficient tuples with F0–F32.

Python uses exact `fractions.Fraction` for `(b0-b1+b2)*2^F/(a0-a1+a2)`, performs independent nearest-even rounding and checks representability plus sentinel preservation. Every device output and status matched; zero mismatches.

Mean cost was 366.06–394.47 cycles (1.53–1.64 us at 240 MHz); maximum observed was 4,534 cycles (18.89 us). The timer surrounds the call only, excluding USB/oracle cost.

## Result

On-device tests confirm the direct full-width Nyquist contract and the `INT32_MIN` alternating-sum boundary. It remains SPECIALIZED because its response point is narrow and it duplicates much of the accepted direct biquad gain machinery; board timings are configuration-specific.
