# ESP32-S3 validation: `rm_chirp_log_step_q`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: DSP / fixed-point exponential chirp state update. Each successful step emits the current-phase advance using the old tuning word and then rescales tuning by a Q1.31 ratio with nearest-even rounding. A rounded result outside uint32 range rejects atomically.

```text
RMDEVICE|DONE|checks=1110440|boundaries=196|exhaustive=10240|invalid=3|random_fullrange=100000|overflow_atomic=1|decay_steps=1000000|oracle_rows=512
```

## Coverage

- 196 combinations of edge phase/tuning words and Q1.31 ratios.
- 10,240 exhaustive cases: tuning words 0..255, eight ratios, and five representative phases.
- Three invalid pointer/alias cases, checking state preservation.
- 100,000 deterministic full-width phase/tuning/multiplier cases checked against a uint64 reference, including expected overflow results and atomic preservation.
- One million continuous decay steps at multiplier 0.5, comparing phase and tuning to the independent reference at each step; nearest-even rounding drives tuning to zero.
- One explicit maximum-tuning growth overflow case.
- 512 seeded full-width transitions checked by Python arbitrary-precision integer arithmetic.
- Candidate Python suite: 3 passed.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified the uploaded image. Validation firmware used 311,288 bytes flash and 22,184 bytes global/static RAM, including the test and serial output code.

Five runs of 100,000 unity-ratio calls averaged 67.34 cycles/call (0.281 us at 240 MHz) through the checked API and 9.04 cycles/call (0.038 us) for inline equivalent arithmetic, a 7.45x ratio. Both loops include a volatile checksum. This timing includes API validation and call overhead; it does not isolate the multiply instruction.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0472_rm_chirp_log_step_q/embedded/esp32s3/verify_device.py
```

The script starts the waiting firmware and verifies 512 streamed transitions with exact Python integer arithmetic. Seed: `0x4721CAFE`.
