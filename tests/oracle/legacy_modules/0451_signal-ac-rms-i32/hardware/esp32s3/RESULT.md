# ESP32-S3 device result: rm_signal_ac_rms_i32

## Disposition and purpose

`SPECIALIZED`. Computes the population RMS of a finite int16 block after removing that block's own signed mean (equivalently, integer population standard deviation around the mean), rounded to nearest-even integer. Category: ADC, vibration, acoustic and sensor AC-level measurement when constant block bias should not contribute.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; isolated implementation compiled into a standalone sketch.
- esptool verified firmware; image 311,288 bytes flash and 22,184 bytes globals/statics. Candidate is stateless; caller supplies the sample block.

## Device tests

PASS: `RMDEVICE|PASS|checks=39535|random_blocks=20000|properties=3000|replay=3000x2`.

An independent oracle accumulates signed sum and squares, then binary-searches the floor integer RMS using the exact inequality `q²*n² <= n*sum(x²)-sum(x)²`; a squared midpoint test applies nearest-even rounding. Tests included 19,530 exhaustive arrays of lengths 1..6 over -2..2, half and endpoint cases, invalid-input output preservation, and 20,000 seeded full-int16 blocks up to length 256. Another 3,000 cases checked translation invariance where shifts remain representable and sign symmetry where negation is valid; 3,000 seeded blocks replayed identically twice.

## Speed and embedded fit

At 240 MHz, average call cost was 1,129.54 cycles (4.71 us) for 16 samples and 5,317.96 cycles (22.16 us) for 256 samples. Inputs varied during timing and outputs fed an observable volatile checksum.

Useful for bounded block AC-level/noise measurements when block-mean DC should be removed mathematically. It is not a streaming high-pass filter: a changing baseline within the block can be obscured, and fractional RMS precision is discarded. Use total RMS when DC matters; use a filter or running estimator for streaming behavior. The implementation is bounded and avoids floating point.

## Reproduction

Compile/upload using FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud for tests and timings.
