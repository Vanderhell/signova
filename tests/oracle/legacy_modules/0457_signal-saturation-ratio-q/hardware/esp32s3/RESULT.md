# ESP32-S3 device result: rm_signal_saturation_ratio_q

## Disposition and purpose

`SPECIALIZED`. Reports the fraction of int32 samples exactly at either representable rail, rounded nearest-even into Q16.16 (0..65536). Category: normalized full-scale saturation telemetry. It does not detect configured ADC limits or upstream clipping events.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 / ESP32 core 3.3.10; isolated C source and standalone test sketch.
- esptool verified image; 310,976 bytes flash and 22,184 bytes global/static data. Stateless, no heap/tables.

## Device tests

PASS marker: `RMDEVICE|PASS|checks=123439|random=100000|stress=3907x256|properties=5000|replay=5000x2`.

An independent oracle counts the two int32 endpoints, multiplies the count by 65,536 in uint64, and rounds the exact quotient/remainder to nearest-even. The board checked all 19,530 vectors of lengths 1..6 over rail/near-rail/ordinary values, 100,000 full-width seeded blocks, 3,907 scans of 256 values (1,000,192 samples), no-clip/full-clip and invalid-input atomicity. Five thousand blocks passed reversal and `x -> -x-1` symmetry; 5,000 seeded blocks replayed identically twice.

## Runtime and embedded fit

At 240 MHz, averages were 378.07 cycles (1.58 us) for 16 samples and 2,305.96 cycles (9.61 us) for 256 samples. Timed input changed each call and output fed a volatile checksum.

Useful where telemetry needs a normalized Q16.16 percentage of int32 rail hits. It is equivalent to composing #456 with a scaled nearest-even division and gave no architectural advantage over that simple composition in the host research. Narrower ADC rails or clipping at the conversion site need configurable threshold checks or an event counter. The output has only 16 fractional bits, so extremely rare events in huge windows may quantize to zero.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
