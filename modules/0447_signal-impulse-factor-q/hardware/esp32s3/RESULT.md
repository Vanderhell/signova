# ESP32-S3 device result: rm_signal_impulse_factor_q

## Disposition and purpose

`SPECIALIZED`. Computes peak absolute sample divided by mean absolute sample for a nonzero int16 block, encoded as truncated Q16.16. Category: vibration and impact/impulse monitoring. It is distinct from form factor (RMS/mean absolute) and crest factor (peak/RMS).

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; standalone harness with candidate C source.
- esptool verified firmware; 310,728 bytes flash and 22,184 bytes global/static data. Candidate itself is stateless; test blocks are caller-owned.

## Device tests

PASS marker: `RMDEVICE|PASS|checks=39532|random_blocks=20000|replay=5000x2|properties=5000`.

The independent integer oracle scans absolute peak and sum, then evaluates `(peak*count*65536)/sum` in uint64. The run covered 19,530 exhaustive arrays (lengths 1..6, values -2..2), endpoint and singleton cases, invalid input and output atomicity, and 20,000 seeded full-int16 blocks of lengths 1..256. Five thousand property cases checked sign-inversion and duplicated-block invariance; a seeded 5,000-block sequence replayed identically twice. All-zero input was rejected as specified.

## Runtime and embedded fit

At 240 MHz, mean call time was 339.42 cycles (1.41 us) for 16 samples and 2,991.00 cycles (12.46 us) for 256 samples. Each timed block varied, and the results fed a volatile rolling checksum.

Useful for a compact impact-sensitive statistic on vibration/current/acoustic blocks. It is not a fault diagnosis by itself and short/noisy windows can produce unstable ratios. A local max/sum scan is a straightforward alternative; use form factor or crest factor when the application means those other ratios. The integer path is bounded but includes uint64 division.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud for the PASS marker and timings.
