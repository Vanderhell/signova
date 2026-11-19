# ESP32-S3 device result: rm_signal_form_factor_q

## Disposition and purpose

`SPECIALIZED`. Computes RMS magnitude divided by mean absolute magnitude for an int16 block, returned as truncated Q16.16. Category: waveform shape diagnostics in ADC, vibration, acoustic, current, or power measurement. It is not crest factor, signed DC mean, or an AC-only statistic.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 and ESP32 core 3.3.10; isolated candidate C source built into a standalone sketch.
- esptool verified firmware. Sketch image: 311,144 bytes flash; 22,200 bytes globals/statics, including 16 bytes used by the two-limb test oracle. The candidate itself is stateless. Sample arrays are caller-owned, up to 512 bytes for 256 int16 samples.

## Tests and outcome

PASS: `RMDEVICE|PASS|checks=23907|random_blocks=20000|replay=5000x2|sign_inversion=5000`.

An independent exact oracle forms the rational squared ratio `count*sum(x^2)*2^32 / sum(abs(x))^2` and binary-searches the Q16.16 result using a two-limb 128-bit comparison. It matched the device implementation for 3,905 exhaustive arrays of lengths 1..5 over -2..2; endpoint and exact ratio-one blocks; 20,000 seeded full-int16 blocks of lengths 1..256; and repeated deterministic 5,000-block runs. A separate 5,000-block sign-inversion property test passed. Zero blocks and invalid pointer/count cases preserved output on failure.

## Runtime and embedded fit

At 240 MHz, average time was 1,675.51 cycles (6.98 us) for 16 samples and 5,785.57 cycles (24.11 us) for 256 samples. Input blocks varied inside the timed loops and results fed a volatile checksum.

Useful for bounded fixed-point waveform-shape diagnostics where amplitude-normalized RMS/mean-absolute ratio is needed without floating point. It is relatively expensive due to 64-bit division and square root; an FPU/DSP library is faster on some targets. The finite block need not be periodic, but DC offset is included and the output truncates to Q16.16.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read 115200-baud USB serial for the PASS marker and timings.
