# ESP32-S3 device result: rm_signal_clearance_factor_q

## Disposition and purpose

`SPECIALIZED`. Computes the defined fixed-point clearance factor for an int16 block: floor-root each absolute magnitude in Q16, average those roots downward, then divide the peak magnitude by the squared average-root value into Q16.16. Category: short-window bearing/rotating-machinery vibration diagnostics. This is a specific quantized contract, not a general RMS or impulse metric.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; isolated C source and standalone device test.
- esptool verified firmware; image 311,176 bytes flash, globals/statics 22,184 bytes. Candidate is stateless and uses no table or heap; test block buffer is caller-owned (128 bytes at count 64).

## Device tests

PASS marker: `RMDEVICE|PASS|checks=13907|random_blocks=10000|properties=2000|replay=2000x2`.

The independent oracle computes each Q16 square root by binary search, then evaluates the documented integer mean and final scaled division directly. It matched 3,905 exhaustive short arrays (length 1..5, samples -2..2), endpoint and sparse blocks, and 10,000 seeded full-int16 blocks of lengths 1..64. Another 2,000 blocks passed sign-inversion and duplication invariance; a 2,000-block sequence replayed identically twice. Zero blocks and invalid pointers/counts were rejected with output preserved.

## Speed and embedded fit

At 240 MHz, mean cost was 15,416.71 cycles (64.24 us) for 16 samples and 59,484.36 cycles (247.85 us) for 64 samples. Each timed call varied a sample and fed a rolling volatile checksum. The bounded runtime is substantial because every input magnitude receives an integer square root.

Useful only when this quantized clearance feature is needed for a short vibration/bearing window on a target where a floating-point feature path is unavailable or undesirable. It is a niche diagnostic that should be interpreted with other signals and machinery context. Impulse factor #447 is much cheaper but has a different denominator. An FPU/DSP library or validated bearing-feature pipeline is preferable when available.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud for the PASS marker and timings.
