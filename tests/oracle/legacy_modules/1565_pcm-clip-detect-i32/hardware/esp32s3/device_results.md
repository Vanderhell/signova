# ESP32-S3 device validation

- Primitive/category: `rm_pcm_clip_detect_i32`, PCM rail-hit detector for digital clipping diagnostics. It flags a block if any sample equals `INT32_MIN` or `INT32_MAX`; this does not infer analog clipping or its cause.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10 with OPI PSRAM. Compile, upload, and flash verification succeeded; 283,717 bytes flash, 21,916 bytes reported globals.
- Test: three deterministic sessions × 53 blocks (159 total), zero mismatches against Python endpoint membership. Covered rail at first/middle/last element, near-rail nonhits, empty/null input, null output and output-preservation sentinel, 65,536-element no-hit and endpoint-hit blocks in PSRAM, and seeded arrays up to 4,096.
- Timing: mixed-suite means 287.29–304.93 µs/block; worst observed call 1,391,995 cycles (5.80 ms), a full 65,536-sample no-hit scan at 240 MHz. Serial transfer excluded.
- Stability: all runs completed without reset, timeout, PSRAM failure, or mismatch.
- Reproduce with `verify_device.py COM36`.
