# ESP32-S3 validation: `rm_wave_amplitude_scale_q`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: DSP / fixed-point waveform amplitude scaling. It multiplies a signed sample by signed Q16.16 gain, rounds nearest-even, and rejects an out-of-range int32 result without changing the caller's output.

```text
RMDEVICE|DONE|checks=105743|boundaries=99|small_exhaustive=5643|invalid=1|random_fullrange=100000|oracle_rows=1024
```

## Coverage

- 99 extreme sample/gain combinations including `INT32_MIN`, `INT32_MAX`, zero, one and half-step-relevant values.
- 5,643 combinations covering samples -256..256 and eleven gain extremes, including positive and negative nearest-even ties.
- Null output rejection.
- 100,000 deterministic full-range int32 sample/gain pairs checked against a separate int64 product and nearest-even reference. Output sentinels are checked on overflow.
- 1,024 deterministic full-range rows compared to Python arbitrary-precision multiplication, exact ties-to-even and int32 range checks.
- Candidate Python suite: 2 passed. The candidate is specialized and isolated, so no production regression applies.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified upload. Validation firmware used 311,144 bytes flash and 22,184 bytes global/static RAM.

Five runs of 200,000 calls averaged 94.49 cycles/call (0.394 us at 240 MHz) through the helper and 60.80 cycles/call (0.253 us) for inline equivalent arithmetic, a 1.55x ratio. Both loops used identical deterministic input generation and checksum work; timing includes helper call and validation overhead.

## Reproduction

Build and upload with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0476_rm_wave_amplitude_scale_q/embedded/esp32s3/verify_device.py
```

The verifier checks every transmitted full-range sample/gain/result tuple using Python arbitrary-precision integers. Seed: `0x4761CAFE`.
