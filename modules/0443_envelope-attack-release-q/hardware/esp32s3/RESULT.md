# ESP32-S3 device result: rm_envelope_attack_release_q

## Disposition and purpose

`SPECIALIZED`. Smooths the absolute magnitude of int32 samples using separate Q0.16 attack and release coefficients, each applied once per update with nearest-even integer rounding. Category: embedded signal processing for audio, vibration, motor-current, or ADC amplitude envelopes. It does not preserve signal sign; coefficients are per-call rather than time-based.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; isolated C candidate built into a standalone sketch.
- esptool verified the flash image: 310,876 bytes flash, 22,184 bytes globals/statics.
- State remains caller-owned; no heap or lookup tables.

## Tests and outcome

PASS: `RMDEVICE|PASS|checks=1223412|longrun=1000000|random=200000|replay=100000x2`.

The on-device oracle independently computes widened absolute magnitude and exact quotient/remainder nearest-even rounding. The suite covered 23,409 exhaustive compact transitions (prior envelope 0..16, target -8..8, and a 9x9 attack/release coefficient grid), both half-way ties, `INT32_MIN`, coefficient endpoints, invalid pointers/coefficients/state and failure atomicity. One million full-width stateful transitions were checked after every step; 200,000 additional random prior-state transitions matched, and a seeded 100,000-update sequence replayed identically.

## Runtime and embedded fit

With varied full-range coefficients and sample values, mean was 93.47 cycles/update (0.389 us at 240 MHz); observed batch range 93.36–93.57 cycles. Timing included a volatile checksum to keep each result observable.

This provides a bounded integer envelope when an MCU needs asymmetric attack and release without floating point. Recompute coefficients if update frequency changes. A float one-pole filter may be simpler or faster on an FPU; peak hold (#441) or linear decrement (#442) is preferable when that is the intended behavior. Small coefficients can leave a quantization dead zone near the target.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The sketch prints tests and timing over USB serial at 115200 baud.
