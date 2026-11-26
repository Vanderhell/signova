# ESP32-S3 device validation

- Primitive/category: `rm_lc_resonance_q`, fixed-point analog component calculation. Estimates ideal LC resonant frequency from L in mH and C in µF; useful for firmware-side filter/oscillator configuration and diagnostics.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload and flash verification succeeded. Firmware 278,659 bytes flash and 21,436 bytes reported globals.
- Test: three deterministic runs × 30,014 cases (90,042 total), zero mismatches. Independent Python oracle uses `math.isqrt` and exact integer quotient/remainder ties-to-even for the documented fixed-point chain. Covered zero values, UINT32 extrema, low/high frequencies, output boundaries, null output/atomic failure, and 30,000 seeded full-width pairs per run.
- Timing: mean 1.54792–1.55360 µs/call; maximum 2,875 cycles (11.98 µs) at 240 MHz. Serial transfer excluded.
- Stability: all sessions completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
