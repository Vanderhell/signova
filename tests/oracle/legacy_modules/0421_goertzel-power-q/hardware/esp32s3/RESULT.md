# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified final image hash.
- Full test sketch: 316,928 bytes flash (24% of 1,310,720), 22,184 bytes globals (6% of 327,680), including runtime, floating DFT reference and harness.

## On-device checks

- PASS 1,815 exhaustive small blocks: all sample vectors of lengths 1..5 over {-1,0,1}, each with five coefficients from -2 to +2 in Q14.
- PASS null samples/output, count 0 and 17, coefficient 32769, with output-preservation checks.
- PASS length-16 alternating INT16_MIN/MAX and constant INT16_MAX fixtures at endpoint coefficients.
- PASS 1,000,000 seeded random full-width int16 blocks of length 1..16 and coefficient range [-32768,32768], compared against a widened integer recurrence reference. The independent Python oracle uses unbounded integers.
- PASS three independent complex DFT comparisons on 16-sample synthetic tones at bins 1, 2 and 3, each within 0.5% of floating complex power.
- PASS 100,000 deterministic random blocks replayed twice with identical rolling hashes.
- Final serial marker: `RMDEVICE|PASS|checks=1001819|million_random=1000000|DFT_bins=3|replay=100000x2`.

## Speed

- 16-sample block: average 719.62 cycles/call; batch averages 719.61..719.65.
- Ten batches of 20,000 calls at 240 MHz using a fixed sample block and coefficient 23170. About 3.00 microseconds per block. This excludes ADC acquisition and coefficient selection. The host benchmark reports a precomputed direct DFT faster, so this target result alone does not justify general integration.

## Use and category

Category: narrowband DSP / single-frequency power. Useful for checking one selected tone in a short ADC/audio/communications block where avoiding a twiddle table matters. The explicit maximum is 16 samples; it returns raw Q30 power and does not normalize by count, window, or input Q scale. Use an FFT for many bins or longer blocks, and compare direct DFT on the target for one fixed bin.
