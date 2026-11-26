# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified image hash.
- Full sketch: 310,776 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680). Caller-owned maximum 256-bin weight buffer is 1,024 bytes.

## On-device checks

- PASS 363 exhaustive weight vectors of lengths 1..5 over {0,1,2}, including zero-total rejection.
- PASS exact Q16 nearest-even ties at 0.5→0 and 1.5→2, plus last-bin centroid.
- PASS null pointers, zero count, all-zero weights and failure atomicity.
- PASS maximum 256-bin all-UINT32_MAX and alternating-zero/max spectra.
- PASS 200,000 seeded full-width uint32 weight arrays of lengths 1..256 against an exact widened weighted-sum oracle.
- PASS 100,000 deterministic full-width spectra replayed twice with matching hashes.
- Final serial marker: `RMDEVICE|PASS|checks=200365|random_spectra=200000|replay=100000x2`.

## Speed

- 16 bins: average 740.53 cycles/call (740.47..740.57), about 3.09 microseconds.
- 256 bins: average 5,805.14 cycles/call (5,805.04..5,805.24), about 24.19 microseconds.
- Ten batches of 10,000 calls at 240 MHz on fixed caller-owned arrays. Cost is O(count); timing includes two 64-bit accumulations, division/remainder and harness loop.

## Use and category

Category: spectral feature extraction. Useful as a compact weighted spectral center/brightness descriptor when bins already have nonnegative weights. The API does not define whether weights mean magnitude, power, or another score; that choice changes the feature. Use caller-owned RAM for the spectrum and decide if Q16.16 bin output meets downstream resolution. It does not compute an FFT, window, or normalize spectral inputs.
