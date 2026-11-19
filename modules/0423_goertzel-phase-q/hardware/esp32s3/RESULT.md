# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified the final image hash.
- Full test sketch: 314,576 bytes flash (24% of 1,310,720), 22,192 bytes globals (6% of 327,680), including runtime and floating `atan2` reference.

## On-device checks

- PASS 1,815 exhaustive small vectors of lengths 1..5 over {-1,0,1}, each with five representative Q14 coefficients.
- PASS invalid pointers/count/coefficient, zero-vector no-phase response and output preservation.
- PASS one-sample positive/negative imaginary-axis fixtures within the specified error tolerance.
- PASS 100,000 seeded full-width int16 blocks, counts 1..16 and Q14 coefficients [-32768,32768]. Reference independently evaluates the documented integer Goertzel vector and uses double-precision `atan2`; circular phase difference stayed within 64 Q0.32 codes.
- PASS 50,000 deterministic random blocks replayed twice with identical hashes.
- Observed maximum circular error: 14 codes (about 3.26e-9 turns); contract limit is 64 codes.
- Final serial marker: `RMDEVICE|PASS|checks=101818|random_vectors=100000|replay=50000x2|max_error=14`.
- An initial test incorrectly demanded exact axis phase. CORDIC approximation is bounded rather than exact; after aligning the axis assertion with the documented 64-code tolerance, the complete flashed test passed.

## Speed

- 16-sample phase extraction: average 4,645.17 cycles/call; batch averages 4,644.99..4,645.28.
- Ten batches of 5,000 calls at 240 MHz using fixed samples and coefficient 23170. About 19.35 microseconds/block, including the 31-step integer CORDIC, Goertzel recurrence and harness. This is a relatively high cost for ISR use; perform it in a scheduled task unless the event-rate budget proves otherwise.

## Use and category

Category: fixed-point narrowband DSP phase. Useful for tone alignment or phase comparison when a short Goertzel block is required and floating `atan2` is unavailable or prohibited. It inherits the 16-sample bound and coefficient quantization of #421; zero vector has no phase. The CORDIC table/code footprint and measured latency make this a narrow specialized choice; normalize/unwrap phase in caller logic as needed.
