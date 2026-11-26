# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified image hash.
- Full sketch: 314,316 bytes flash (23% of 1,310,720), 22,192 bytes globals (6% of 327,680), including double log/exp oracle.

## On-device checks

- PASS 780 exhaustive nonzero vectors of lengths 1..4 over weights {0,1,2,3,4}; all-zero vectors rejected.
- PASS exact uniform/equal-weight result, mixed-zero result, maximum uint32 weights and two-weight closed form `[1,4]`.
- PASS null pointers, zero count, count 65, all-zero input and output preservation on failure.
- PASS 10,000 seeded full-width spectra, including equal, clustered and arbitrary weights, compared with double-precision geometric/arithmetic mean oracle. Maximum observed absolute output error was 1 Q0.16 code; this is observed coverage, not a proved global bound.
- PASS 10,000 deterministic positive spectra replayed twice with matching hashes.
- Final serial marker: `RMDEVICE|PASS|checks=10781|random_spectra=10000|replay=10000x2|max_error=1`.

## Speed

- 16 bins: average 21,798.97 cycles/call (21,798.88..21,799.21), about 90.8 microseconds at 240 MHz.
- 64 bins: average 76,870.49 cycles/call (76,870.26..76,871.27), about 320.3 microseconds.
- Ten batches of 5,000 calls per size using fixed positive weights. This is very expensive for frequent real-time updates; computation includes integer log/exp series and multiple divisions.

## Use and category

Category: spectral flatness / tone-versus-noise feature extraction. Useful only for short spectra when floating-point log/exp is unavailable or unacceptable and the observed approximation quality is adequate for the application. It does not define whether weights should be magnitude or power, and no global error proof exists. A real-time classifier may prefer calibrated lookup/log approximations with a specified error budget or floating DSP if available.
