# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified image hash.
- Full test sketch: 310,828 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680). The maximum sample window is caller-owned, 255×4 = 1,020 bytes; the harness also uses a fixed 255-sample local buffer.

## On-device checks

- PASS exhaustive all arrays of lengths 1..5 over {-2,-1,0,1,2}: 3,905 arrays checked against an exact signed integer quotient/remainder reference.
- PASS null pointers and zero count with failure atomicity.
- PASS nearest-even ties: 0.5→0, 1.5→2, −1.5→−2, −2.5→−2.
- PASS maximum 255-element alternating INT32_MIN/MAX, all-min and all-max windows.
- PASS 200,000 seeded full-width windows with counts 1..255, checked against widened exact arithmetic and the property that rounded mean stays within input min/max.
- PASS 100,000 deterministic random windows replayed twice with equal rolling hashes.
- Final serial marker: `RMDEVICE|PASS|checks=203908|random_windows=200000|stable_replay=100000x2`.
- No long-run state test applies: each call recomputes an exact mean from its input window and retains no state.

## Speed

- 16 samples: average 421.97 cycles/call (batch averages 421.95..422.02), approximately 1.76 µs at 240 MHz.
- 255 samples: average 3,069.90 cycles/call (3,069.85..3,069.92), approximately 12.79 µs.
- Ten batches of 20,000 calls per size; fixed caller-owned data. Includes summing, division/remainder, loop and sink. Cost scales linearly with count; stack/RAM for the input window is caller-owned.

## Use and category

Category: block filtering / sensor averaging. Useful for short low-rate sample windows when exact deterministic nearest-even mean and no persistent filter state are desired. It does not maintain a ring buffer, provide a running average, or reject outliers. For a continuous stream, a moving-average state structure may avoid rescanning the window; for noise rejection, use a robust statistic. Use a smaller integer accumulator only after proving its worst-case sum range.
