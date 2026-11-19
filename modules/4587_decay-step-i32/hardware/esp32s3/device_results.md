# ESP32-S3 device result: rm_decay_step_i32

Date: 2026-11-06. Device: ESP32-S3 revision v0.2, Arduino-ESP32 3.3.10, USB Serial/JTAG, CPU fixed at 240 MHz.

## Device checks

Compiled and flashed the isolated C source. Three passes of 21,651 pairs (64,953 calls) covered every value -64..64 crossed with decrements 0..128, INT32_MIN/MAX, UINT32_MAX decrement, exact-to-zero and overshoot cases, and 5,000 seeded full-width pairs per pass. All results matched an independent Python arbitrary-precision magnitude/saturation model.

A separate actual one-million-step on-device recurrence started at INT32_MIN with decrement 12,345. Final value was zero; a rolling 32-bit hash across every intermediate state matched the independently computed host sequence (`0xfc1b4031`). The first checker run exposed a Python harness variable-shadowing bug in the final-value comparison; the checker was corrected and the full device test rerun successfully.

Direct calls: mean 30.965 cycles, observed max 4,307. Stateful chain: mean 24.487 cycles/update at 240 MHz. Observed maxima are not WCET guarantees. Firmware: 278,671 bytes flash (21% of 1,310,720-byte application limit), 21,436 bytes globals (6% of 327,680-byte internal RAM limit). Reproduce with `python verify_device.py COM36`.

## Use

Moves a signed residual toward zero by a fixed raw amount per update and never crosses zero. Useful for deterministic controller-error, residual, or score release when update cadence is stable. This is a specialized linear-decay recurrence. Use a timer policy for variable cadence, an exponential smoother for multiplicative decay, or an inline guarded subtraction for one isolated call site.
