# ESP32-S3 device result: `rm_debounce_edge_lockout`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 310,584 bytes; flashed `.bin` was 310,736 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Harness/runtime included.

## On-device validation

Serial result: `RMDEVICE|rm_debounce_edge_lockout|PASS|known=8|longrun=1000000|lockout=37|checksum=3595921216|cycles_x100=5043|min_x100=5043|max_x100=5043|cpu_mhz=240|sink=0`.

- Fixed vectors verified immediate first edge, one tick before expiry, acceptance exactly at expiry, uint32 wrap, lockout zero, ambiguous elapsed interval above half range, invalid initialization marker, and invalid lockout.
- One million seeded samples with irregular 0–999 tick increments and lockout 37 matched an independent model of timestamp, initialization, and stable value after every update across timer wrap.
- Invalid calls preserved timestamp, initialization marker, and stable output.

## Timing and embedded assessment

Ten batches of 100,000 inputs with 10-tick cadence, alternating levels every 100 samples, and lockout 250 measured 50.43 cycles/call (50.43–50.43), about 210 ns at 240 MHz. It is bounded O(1). It is only useful where immediate first-edge response and intentional loss of subsequent reversals are acceptable (for example, noncritical event-rate limiting). It is unsafe as a general mechanical debounce if a suppressed reversal carries meaning; use time-based stability debounce or queue events instead.

## Harness

`esp32s3.ino` links the isolated candidate C implementation; the model uses separate timestamp/marker fields. Seed: `0x524D0184`.