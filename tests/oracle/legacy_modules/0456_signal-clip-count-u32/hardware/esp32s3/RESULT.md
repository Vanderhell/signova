# ESP32-S3 device result: rm_signal_clip_count_u32

## Disposition and purpose

`SPECIALIZED`. Counts int32 samples exactly equal to `INT32_MIN` or `INT32_MAX`. Category: full-scale rail diagnostics after fixed-width arithmetic/signal processing. It does not detect configurable ADC rails or clipping that occurred earlier in a narrower conversion.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; isolated C candidate built into standalone sketch.
- esptool verified firmware; flash 310,760 bytes and globals/statics 22,184 bytes. Candidate has no state, heap, or tables.

## Device tests

PASS marker: `RMDEVICE|PASS|checks=123438|random=100000|stress=3907x256|properties=5000|replay=5000x2`.

The independent oracle counts endpoint equality. Coverage includes all vectors of length 0..6 over `{INT32_MIN,-1,0,1,INT32_MAX}` (19,531 vectors), null/empty semantics and output atomicity, 100,000 seeded full-width blocks, and 3,907 full scans of 256 samples (1,000,192 scanned samples). Five thousand cases checked reversal and the rail-pair symmetry `x -> -x-1`; 5,000 seeded blocks replayed identically twice.

## Speed and embedded fit

At 240 MHz, mean cost was 301.81 cycles (1.26 us) for 16 values and 3,669.31 cycles (15.29 us) for 256 values. Timed data varied and output fed a volatile checksum.

Useful for logging exact int32 rail hits in a processed signal block. For ADCs with narrower rails, count configurable thresholds instead. If clipping is known at conversion time, increment the diagnostic counter at the saturation site; a later scan cannot recover that history. This primitive is a simple equality scan and remains specialized.

## Reproduction

Compile/upload using FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud for PASS/timing.
