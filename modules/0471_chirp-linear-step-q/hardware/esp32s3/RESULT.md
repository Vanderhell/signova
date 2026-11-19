# ESP32-S3 validation: `rm_chirp_linear_step_q`

## Result and category

PASS on the RoundMath ESP32-S3 dongle v0.2 at 240 MHz, COM36 (USB-Serial/JTAG). Category: DSP / discrete chirp state update. Per sample, phase advances by the old tuning word and the tuning word advances by the signed slope converted modulo 2^32.

```text
RMDEVICE|DONE|checks=1104419|boundaries=320|exhaustive=4096|invalid=3|random=100000|long_run=1000000|oracle_rows=512
```

## Coverage

- 320 combinations from boundary phase/frequency words and signed slopes including `INT32_MIN`, -1, 0, 1, `INT32_MAX`.
- Exhaustive 4-bit phase, frequency, and signed slope: 4,096 triples.
- Three invalid-pointer and alias cases.
- 100,000 deterministic random full-width phase/frequency/slope cases, checking both resulting state words.
- One million continuous updates checked against the modulo-2^32 closed form.
- 512 seeded streamed rows checked by Python arbitrary-precision integer arithmetic.
- Candidate Python suite: 3 passed.

## Runtime and footprint

Arduino CLI 1.4.1, ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. esptool verified the upload. Firmware footprint: 310,884 bytes flash and 22,184 bytes global/static RAM, including test code and diagnostics.

Five 100,000-call runs averaged 47.27 cycles/call (0.197 us at 240 MHz) through the API, compared with 11.05 cycles/call (0.046 us) for inline additions. Both loops include a volatile checksum. This measurement shows the relative overhead for this build; it does not isolate instruction latency.

## Reproduction

Build and upload this sketch with the FQBN above, then run:

```powershell
python research/batch_0001_1000/0471_rm_chirp_linear_step_q/embedded/esp32s3/verify_device.py
```

The verifier starts the waiting firmware and checks the 512 streamed state transitions. Seed: `0x4711CAFE`.
