# ESP32-S3 device validation

## Target and harness

- ESP32-S3 v0.2 at 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 core 3.3.10; isolated candidate implementation linked into the harness.
- Build report: 278,527 bytes program storage and 37,820 bytes global RAM. The latter includes a test-only static array of 4,096 `int32_t` coefficients (16 KiB); the candidate itself is stateless and constant-memory.

## Workload and oracle

Three seeds (0x3338c0de–0x3338c0e0), 19,851 cases per run (59,553 total). Each run includes the 9,840 exhaustive vectors of lengths 1–8 over `{-1,0,1}`, all-zero/all-nonzero/extreme small arrays, null/zero-count/null-output cases with sentinel preservation, 1,024- and 4,096-element all-zero/all-nonzero/sparse arrays, and 10,000 seeded full-width arrays of lengths 1–128 with a deliberate zero fraction.

Python independently counts `coefficient != 0` over arbitrary signed integers. Every count and status matched; zero mismatches across the three runs.

Mean cost was 446.82–449.20 cycles (1.86–1.87 us at 240 MHz); maximum observed was 56,206 cycles (234.19 us) for a 4,096-element complete scan. Only the API interval is timed; USB transfer and host oracle are excluded.

## Result

The target confirms an exact full scan, including all-zero, all-active, and sparse layouts. It does not benchmark a sparse FIR kernel; active count alone cannot predict position-dependent control flow, data movement, or target cycle savings. Harness global RAM includes the test buffer, not candidate state.
