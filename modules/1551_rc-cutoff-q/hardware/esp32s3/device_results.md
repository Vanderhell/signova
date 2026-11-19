# ESP32-S3 device validation

- Primitive/category: `rm_rc_cutoff_q`, first-order passive RC filter calculation. Returns Q16.16 cutoff frequency from resistance in ohms and capacitance in nanofarads; useful when sizing/validating analog sensor anti-alias filters.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload and flash verification succeeded. Firmware 278,567 bytes flash, 21,436 bytes reported globals.
- Test: three deterministic runs × 30,016 cases (90,048 total), zero mismatches against Python exact rational nearest-even oracle using K=10,430,378,350,470. Covered half ties (`R*C=4`), zero inputs, low/high cutoffs, output overflow, UINT32 extremes, null output/atomic failure, and 30,000 seeded full-width pairs per run.
- Timing: means 0.46086–0.46337 µs/call; maximum 1,220 cycles (5.08 µs) at 240 MHz. Serial transfer excluded.
- Stability: all sessions completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
