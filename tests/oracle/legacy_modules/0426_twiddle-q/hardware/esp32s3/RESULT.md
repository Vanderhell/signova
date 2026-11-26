# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified image hash.
- Full sketch: 316,588 bytes flash (24% of 1,310,720), 22,192 bytes globals (6% of 327,680), including double-precision trig oracle.

## On-device checks

- PASS all 65,536 evenly spaced phases across the complete uint32 turn, compared component-by-component to correctly rounded `nearbyint(32768*sin/cos(theta))`.
- PASS 100,000 seeded random phases against the same independent double-precision trig oracle; maximum component error was exactly 1 Q15 output unit, matching the contract.
- PASS phase axes, wrap and values immediately around each quadrant boundary.
- PASS invalid null and aliased outputs; output storage remains unchanged on failure.
- PASS 20,000 quarter-turn symmetry and unit-circle radius checks.
- Final serial marker: `RMDEVICE|PASS|checks=165548|grid=65536|random=100000|symmetry=20000|max_error=1`.

## Speed

- Average 1,861.17 cycles/call; batch averages 1,861.03..1,861.36.
- Ten batches of 10,000 random phases at 240 MHz; about 7.75 microseconds per twiddle pair. This measures the 16-iteration fixed-point CORDIC and harness, not phase accumulator or downstream DSP work.

## Use and category

Category: fixed-point trigonometry / DSP twiddle generation. Useful when phase changes dynamically and storing a large sine/cosine table or using floating trig is unsuitable. For fixed FFT sizes/frequencies, a lookup table or precomputed constants are usually faster and may be smaller. At this measured rate, keep it out of hard real-time high-rate loops unless the cycle budget allows it.
