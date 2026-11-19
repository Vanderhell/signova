# ESP32-S3 device validation

## Target and harness

- ESP32-S3 v0.2 at 240 MHz, native USB-Serial/JTAG COM36.
- Arduino-ESP32 3.3.10; isolated C candidate linked into the test harness.
- Build report: 278,607 bytes program storage and 37,820 bytes global RAM. The harness contributes a test-only 4,096-entry (16 KiB) static buffer; the primitive itself uses constant auxiliary memory.

## Workload and oracle

Three deterministic seeds (0x3339c0de–0x3339c0e0), 19,855 cases per run (59,565 total). Each run contains all 9,840 vectors of lengths 1–8 over `{-1,0,1}`, all-zero and endpoint/interior-zero examples, invalid null/zero-count/aliased-output cases, 1,024- and 4,096-tap all-zero/edge-padded/interior-nonzero arrays, and 10,000 seeded full-width arrays of lengths 1–128 with sparse zeros.

The independent Python oracle directly enumerates nonzero indices, returns the first-to-last inclusive envelope, and canonicalizes all-zero arrays to `(0,0)`. It checks transactional preservation for invalid calls. All outputs and statuses matched; zero mismatches.

Mean cost was 350.30–360.87 cycles (1.46–1.50 us at 240 MHz); maximum observed was 37,241 cycles (155.17 us) for a 4,096-tap full scan. Only the function call is timed. Harness RAM includes its 16 KiB input buffer, not candidate storage.

## Result

The target confirms leading/trailing trim boundaries, retained interior zeros, and the all-zero canonical result. Runtime scales with full `count`, including all-zero arrays, because the exact last nonzero index requires a complete scan. Callers should compute/cache this metadata during coefficient loading when possible.
