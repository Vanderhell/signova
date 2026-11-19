# ESP32-S3 device result: rm_nco_frequency_word_u32

## Disposition and purpose

`SPECIALIZED`. Converts a requested integer frequency to a nearest-even Q0.32 phase increment for a modulo-2^32 NCO accumulator. Category: DDS/NCO waveform synthesis and phase-accumulator control. Input frequency must satisfy `0 <= f < sample_rate`; a rounded result of 2^32 wraps to word zero by contract.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 and ESP32 core 3.3.10; standalone sketch with isolated C source.
- esptool verified image; 310,540 bytes flash and 22,184 bytes global/static data. Candidate is stateless, heap-free.

## Device tests

PASS: `RMDEVICE|PASS|checks=332900|random=300000|scale=100000|replay=50000x2`.

An independent oracle generates 32 fractional quotient bits by restoring division, then applies exact remainder nearest-even rounding and the specified modulo wrap. It checked all valid frequencies for sample rates 1..256 (32,896 pairs), invalid and wrap-boundary cases, 300,000 seeded full-width valid pairs, and 100,000 ratio-preserving scaled pairs. A seeded 50,000-pair replay matched itself. Invalid inputs were checked to preserve output.

## Speed and embedded fit

At 240 MHz, varied audio-range rates averaged 264.81 cycles/call (1.10 us); full-width sample-rate cases averaged 236.32 cycles/call (0.98 us). Firmware used 310,540 bytes flash and 22,184 bytes globals/statics. Timing fed a rolling volatile checksum.

Useful for an embedded NCO/DDS phase accumulator when frequency is configured in integer Hz and a deterministic tuning word is required. It does not generate samples or track phase. Ensure the caller understands that the closest representable word to a frequency just below the sample rate can round to 2^32 and wrap to zero; near-Nyquist use and alias policy belong to the application. A fixed-point ratio-to-word composition is an alternative if already available.

## Reproduction

Compile/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.
