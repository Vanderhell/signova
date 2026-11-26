# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified application hash.
- Full sketch: 310,856 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680). Caller owns the 1,024-byte maximum weight array.

## On-device checks

- PASS 6,820 exhaustive cases: all 1,364 vectors of lengths 1..5 over {0,1,2,3}, evaluated at thresholds 0, 1, 0.5, 65535 and 65536 in Q0.16.
- PASS threshold 0 returns bin 0; threshold 1.0 returns the first bin reaching the full sum; explicit gaps and all-UINT32_MAX vectors.
- PASS null, zero count, count 257, threshold 65537 and all-zero weights with failure atomicity.
- PASS 200,000 seeded full-width spectra with lengths 1..256 and arbitrary Q0.16 thresholds against exact uint64 cumulative-weight inequality.
- PASS 100,000 deterministic spectra replayed twice with matching hashes.
- Final serial marker: `RMDEVICE|PASS|checks=206822|random_spectra=200000|replay=100000x2`.

## Speed

- 16 bins: average 418.07 cycles/call (418.01..418.13), about 1.74 microseconds at 240 MHz.
- 256 bins: average 5,594.26 cycles/call (5,594.23..5,594.42), about 23.31 microseconds.
- Ten batches of 10,000 calls per size on fixed weights with threshold 0.5. Work is O(count) for total and cumulative scans; timing includes both scans and 64-bit products/comparisons.

## Use and category

Category: spectral quantile / rolloff feature. Useful to identify the first bin containing a selected fraction of nonnegative spectrum weight. It returns a discrete bin without interpolation; threshold zero intentionally returns bin zero. Caller defines magnitude-versus-power weights and handles physical frequency mapping. For continuous streams, avoid repeated full-spectrum scans when a running or partial sum is available.
