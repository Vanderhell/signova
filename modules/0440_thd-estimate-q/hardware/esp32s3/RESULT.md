# ESP32-S3 device result: rm_thd_estimate_q

## Disposition and purpose

`SPECIALIZED`. Computes a linear Q16.16 RMS total-harmonic-distortion ratio from a fundamental power and up to 15 higher-harmonic powers. This is a DSP/power-quality diagnostic primitive; it does not perform spectral analysis or return percent/dB.

## Device and build

- Board: ESP32-S3 dongle, revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Build: Arduino CLI 1.4.1, ESP32 core 3.3.10; isolated C implementation compiled into a standalone sketch.
- Flashing: image verified by esptool.
- Sketch image: 310,916 bytes; global/static data: 22,184 bytes.
- Candidate has no heap use or persistent state; caller provides at most 16 uint16_t powers.

## Device test results

- PASS marker: `RMDEVICE|PASS|checks=206561|random=200000|replay=100000x2`.
- 6,560 exhaustive compact vectors: count 1..4, fundamental 1..8, harmonics 0..8.
- Full-range boundary vector: all 15 harmonic powers UINT16_MAX, fundamental 1.
- Invalid null pointers, count 0/17 and zero fundamental checked; output preservation checked where applicable.
- 200,000 seeded vectors over supported counts and uint16 power range matched an independent 64-bit binary-search and exact midpoint oracle.
- 100,000 deterministic vectors were run twice and produced identical result hashes.
- Oracle development caught an intermediate-multiplication overflow in the test oracle; it was replaced by an overflow-safe quotient comparison. Replay generation was constrained to valid nonzero fundamentals. Final full device run passed after both corrections.

## Speed and use

At 240 MHz, a 16-power input averaged 1,177.89 cycles/call (about 4.91 us); observed batch range was 1,177.86–1,178.01 cycles/call. Benchmark varied one harmonic input on each call and accumulated a volatile checksum to retain work.

Useful on MCU power-quality, motor, vibration, or audio diagnostics that already have a short list of consistently scaled harmonic powers and need a deterministic linear THD ratio without floating-point math. Not useful for raw waveform inputs before spectral estimation, more than 15 harmonics, dB/percent output, or systems where floating-point sqrt is cheaper.

## Reproduction

Compile and upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, then read the 115200-baud USB serial output. The standalone `esp32s3.ino` contains the on-device tests and independent oracle.
