# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified the application image hash.
- Full sketch: 317,580 bytes flash (24% of 1,310,720), 22,184 bytes globals (6% of 327,680). Caller-owned 64-sample cosine/sine/sample arrays use 640 bytes total.

## On-device checks

- PASS 551,880 exhaustive small cases: lengths 1..4, sample alphabet {-1,0,1}, twiddle alphabet {-16384,0,16384} for both cosine and sine.
- PASS null arrays and outputs, count 0/65, aliased output pointers, out-of-range cosine/sine twiddles, and unchanged outputs on failure.
- PASS 64-sample extrema using INT16_MIN/MAX and twiddles ±32768.
- PASS 200,000 seeded full-width random blocks of length 1..64 against exact int64 accumulation.
- PASS direct complex DFT checks on 16-sample tones for bins 1 and 3, using independently generated floating trigonometric references and Q15-quantized caller twiddles.
- PASS 50,000 maximum-length blocks replayed twice with identical rolling hashes.
- Final serial marker: `RMDEVICE|PASS|checks=751883|random_blocks=200000|replay=50000x2|DFT_bins=2`.

## Speed

- 64-sample selected bin: average 3,329.59 cycles/call; batch averages 3,329.51..3,329.70.
- Ten batches of 10,000 calls at 240 MHz using precomputed twiddles; about 13.87 microseconds/bin. Includes 64 signed 16×32-bit products/accumulations and caller pointer/range validation, but excludes twiddle generation.
- Three caller arrays consume 640 bytes for N=64. For more bins or longer sequences, an FFT is likely more suitable.

## Use and category

Category: selected-bin DFT / spectral DSP. Useful when only one or a few bins are required and the application can provide/reuse quantized twiddle tables. The routine does not generate coefficients, normalize by N, window samples, or compute magnitude/phase. Compare table ROM and target throughput with Goertzel and FFT alternatives before choosing it.
