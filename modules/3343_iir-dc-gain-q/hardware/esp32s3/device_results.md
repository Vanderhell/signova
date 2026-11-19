# ESP32-S3 device validation

## Target and firmware

- ESP32-S3 v0.2 at 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 core 3.3.10; isolated candidate C implementation linked into the harness.
- Build report: 278,995 bytes program storage and 21,436 bytes global RAM. The function is stateless and allocation-free.

## Workload and oracle

Three deterministic runs (0x3343c0de–0x3343c0e0), 35,633 cases each (106,899 total). Each run exhaustively checks all numerator triples from `[-2,2]^3`, denominator tap pairs from `[-2,2]^2`, and Q0–Q4; directed signed ties, zero denominator, Q31 full-width overflow and endpoint cases, invalid F/null output; and 20,000 seeded full-width coefficient tuples with F0–F32.

Independent Python `fractions.Fraction` computes the exact aggregate ratio and nearest-even output; it separately checks denominator-zero, invalid scale, output range, and sentinel preservation. All results and error statuses matched on the device with zero mismatches.

Mean cost was 407.80–424.23 cycles (1.70–1.77 us at 240 MHz); maximum observed was 4,859 cycles (20.25 us). The function call alone was timed, excluding serial and oracle work.

## Result

Device testing confirms the exact signed rational rounding contract, including the bounded Q31 quotient path, on the tested target. The candidate remains specialized because it is a narrow normalized-biquad diagnostic and incurs 64-bit division/quotient work; host and board figures are configuration-specific.
