# ESP32-S3 device validation

- Primitive/category: `rm_pcm_envelope_q_experiment`, stateful PCM amplitude envelope follower with separate Q0.16 attack/release coefficients; useful for audio level meters, compressor sidechains, and signal diagnostics.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload, and flash verification succeeded. Firmware 278,555 bytes flash and 21,436 bytes reported globals.
- Test: three sessions, 100,000 + 10,000 + 10,000 updates (120,000 total), all state values checked after every call against Python `Fraction` nearest-even recurrence; zero mismatches. The 100k sequence included full-scale positive/negative samples, random int32 values, attack/release alpha 0 and 65536, random coefficients, invalid alpha rejection, null-state calls, and isolated out-of-domain state resets followed by valid recovery. State trajectory was verified at each step.
- Timing at 240 MHz: session means 0.27222–0.27269 µs/update; maximum observed call 1,144 cycles (4.77 µs).
- Stability: 100,000-step sustained sequence plus two independent 10,000-step sequences completed with no reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.
