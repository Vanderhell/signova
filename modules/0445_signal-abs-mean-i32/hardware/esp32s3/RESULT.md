# ESP32-S3 device result: rm_signal_abs_mean_i32

## Disposition and purpose

`SPECIALIZED`. Computes the nearest-even integer mean of absolute magnitudes in an int32 sample block, including exact handling of `INT32_MIN`. Category: block-based ADC, vibration, acoustic, and current signal diagnostics. This is mean absolute amplitude, not RMS or signed DC mean.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 and ESP32 core 3.3.10; candidate C compiled into a standalone sketch.
- esptool verified the flashed image. Sketch flash usage 310,528 bytes; global/static memory 22,184 bytes. The test and candidate use a caller-provided 1 KiB sample buffer at maximum count.

## Tests and outcome

PASS marker: `RMDEVICE|PASS|checks=219533|random_blocks=200000|replay=50000x2`.

The independent device oracle widens samples to int64 before absolute value, accumulates in uint64, and applies quotient/remainder nearest-even rounding. Tests covered 19,530 exhaustive arrays of lengths 1..6 over -2..2; `INT32_MIN`/`INT32_MAX`; both even/odd half-tie decisions; null and zero-count rejection with output preservation; 200,000 seeded full-width blocks of lengths 1..256; and two identical replays of 50,000 blocks.

## Speed and embedded fit

At 240 MHz, mean call cost was 391.61 cycles (1.63 us) for 16 samples and 2,318.50 cycles (9.66 us) for 256 samples. Timed buffers changed on each call and the outputs fed a rolling volatile checksum.

Useful when a firmware block is already contiguous and an exact integer mean absolute amplitude is desired. For incremental acquisition, `rm_accumulate_abs_i32` plus count and final division gives more flexibility. Use RMS or a signed mean when those are the desired physical quantities. The implementation is one-pass and fixed-memory, but uint64 division adds cost.

## Reproduction

Compile/upload using FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read 115200-baud USB serial for the PASS marker and timing.
