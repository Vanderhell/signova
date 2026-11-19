# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified final application hash.
- Full sketch with both magnitude and required #421 power implementation: 311,004 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680), including runtime and harness.

## On-device checks

- PASS 1,815 exhaustive small sample/coefficient combinations (lengths 1..5, values {-1,0,1}, five Q14 coefficients).
- PASS invalid null/count/coefficient and output-preservation cases.
- PASS full-width alternating INT16_MIN/MAX and constant maximum sample blocks, including 16 samples.
- PASS 1,000,000 seeded full-width blocks (1..16 samples, int16 samples, Q14 coefficient) with exact floor-sqrt binary-search oracle and invariant `m² <= P < (m+1)²`.
- PASS 100,000 deterministic random blocks replayed twice with equal rolling hashes.
- Final serial marker: `RMDEVICE|PASS|checks=1001819|million_random=1000000|replay=100000x2`.
- Power is computed by the separately tested #421 Goertzel implementation; the magnitude oracle independently binary-searches the integer square root rather than repeating the production restoring-square-root algorithm.

## Speed

- 16-sample magnitude: average 1,321.86 cycles/call; batch averages 1,321.85..1,321.92.
- Ten batches of 20,000 calls at 240 MHz on a fixed block; about 5.51 microseconds per block, including #421 recurrence, integer square root, call/loop and sink. #421 alone measured 719.62 cycles on the same board, so the magnitude extraction adds about 602 cycles in this harness.

## Use and category

Category: narrowband DSP amplitude extraction. Useful when a short Goertzel block needs integer magnitude without floating square root. It inherits #421's 16-sample cap and raw Q15 convention; output is not normalized by block length. Use power alone when squared amplitude suffices, or compare direct DFT/FFT and hardware DSP options when throughput matters.
