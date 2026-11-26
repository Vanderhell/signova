# ESP32-S3 device result: `rm_pulse_burst_detect_u32`

## Device and build

- ESP32-S3 revision v0.2, CPU 240 MHz; USB serial/JTAG on COM36.
- Arduino-ESP32 3.3.10 / Xtensa GCC 14.2.0; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Flash upload completed and esptool verified the image hash.
- Arduino reported sketch usage 310,772 bytes; flashed `.bin` was 310,928 bytes (24% of 1,310,720-byte app partition). Global data 22,192 bytes (6% of 327,680-byte SRAM). Includes harness/runtime.

## On-device validation

Serial result: `RMDEVICE|rm_pulse_burst_detect_u32|PASS|known=9|longrun=1000000|bursts=808|checksum=1103118095|cycles_x100=8138|min_x100=8137|max_x100=8138|cpu_mhz=240|sink=0`.

- Fixed vectors checked first pulse initialization, within-window count threshold, exact half-open window end restarting at count one, rollover, ambiguous half-range reset, saturating `UINT32_MAX` count, and invalid initialization marker preserving state and output.
- One million deterministic pulse events with window 250 and minimum count 7 matched an independent uint64 modular-elapsed model after every event. The sequence mixed repeated timestamps, ordinary intervals, timer wrap, and ambiguous long jumps; 808 events were reported as burst members.
- The contract counts multiple events at the same timestamp separately. Window/minimum configuration must remain fixed during a sequence.

## Timing and embedded assessment

Ten batches of 100,000 pulse events spaced by 3 ticks, window 1,000, and threshold 20 measured 81.38 cycles/call (81.37–81.38), about 339 ns at 240 MHz. It uses constant time and 12-byte caller state on the target's corresponding struct layout. Useful for fixed-window pulse-cluster diagnostics/classification; not suitable for sliding-window rates, pulse-period measurement, or missing-pulse alarms. A local timestamp/count pair may be simpler at one call site.

## Harness

`esp32s3.ino` links the isolated candidate C implementation; deterministic seed `0x524D0192`.