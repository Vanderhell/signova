# ESP32-S3 device result: `rm_pulse_train_count_u32`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 310,724 bytes; flashed `.bin` was 310,880 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Harness/runtime included.

## On-device validation

Serial result: `RMDEVICE|rm_pulse_train_count_u32|PASS|known=9|longrun=1000000|resets=994|count=9|checksum=2885658123|cycles_x100=6532|min_x100=6532|max_x100=6533|cpu_mhz=240|sink=0`.

- Fixed vectors tested first event, exact `max_gap` joining the train, `max_gap+1` resetting to one, timer rollover, saturating count at `UINT32_MAX`, invalid initialized marker, invalid gap values, and null output.
- One million deterministic pulse timestamps matched an independent widened-modular-difference model after every update. Inputs mixed repeated timestamps, gaps through the valid threshold, larger gaps, and timer wrap; 994 train resets were observed.
- Count output and caller-owned `(last_pulse,count,initialized)` state matched on every update.

## Timing and embedded assessment

Ten batches of 100,000 pulses spaced 3 ticks apart with `max_gap=1000` measured 65.32 cycles/call (65.32–65.33), about 272 ns at 240 MHz. It is a bounded O(1) train-length counter for encoder, flow-sensor, or digital-interface pulse groups. The threshold uses adjacent-edge gaps, so it differs from fixed windows anchored at the first pulse. It does not average periods, detect missing pulses as a separate event, or handle multiple timer wraps between calls.

## Harness

`esp32s3.ino` links the isolated candidate and uses an independent widened uint64 modular-difference model. Seed: `0x524D0193`.