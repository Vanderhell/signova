# ESP32-S3 device result: rm_signal_dc_offset_i32

## Disposition and purpose

`SPECIALIZED`. Computes a signed int32 block mean with nearest-even rounding. Category: ADC baseline and sensor zero-offset estimation, load-cell/current bias, and block DC measurement. It returns an integer estimate; it neither filters the signal nor mutates samples.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; isolated C source built into standalone test firmware.
- esptool verified image. Firmware: 311,028 bytes flash, 22,184 bytes global/static data. No heap or persistent candidate state.

## Device tests

PASS marker: `RMDEVICE|PASS|checks=219535|random_blocks=200000|permutation=5000|replay=5000x2`.

The independent oracle accumulated positive and negative magnitudes separately in uint64, then rounded the signed absolute quotient/remainder to nearest-even. It passed 19,530 exhaustive short arrays over -2..2; signed extrema and positive/negative half ties; invalid pointers/count with output preservation; and 200,000 seeded full-width blocks up to 256 samples. Another 5,000 blocks passed permutation invariance, and the seeded 5,000-block sequence replayed identically twice.

## Speed and embedded fit

Measured mean was 451.79 cycles (1.88 us) for 16 samples and 2,862.26 cycles (11.93 us) for 256 samples at 240 MHz. Input changed on every timed call and results fed a volatile checksum.

Useful for block ADC/sensor baseline measurements with reproducible nearest-even integer output. It does not provide a continuously tracked offset; streaming systems may prefer a running sum or a filter/high-pass estimator. Caller must provide valid storage for the count. The sum remains safely bounded in int64 over the declared uint32 count domain.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud for the PASS marker and timing.
