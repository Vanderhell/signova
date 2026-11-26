# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified final image hash.
- Full sketch: 311,328 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680), including runtime and test harness.

## On-device checks

- PASS 2,025 exhaustive small complex A/B cases over components {-1,0,1} and 25 Q15 twiddle combinations spanning [-1,1] per component.
- PASS algebraic fixtures for zero twiddle, unity twiddle and +j rotation.
- PASS null input/output, aliased outputs and out-of-range twiddle components; failure leaves outputs unchanged.
- PASS 200,000 seeded full-width complex int16 inputs and valid int32 Q15 twiddles against an independent widened nearest-even oracle for the combined products.
- PASS 100,000 deterministic full-width butterflies replayed twice with equal rolling hashes.
- Final serial marker: `RMDEVICE|PASS|checks=202025|random=200000|replay=100000x2`.

## Speed

- Average 168.86 cycles/call; batch averages 168.85..168.90.
- Ten batches of 20,000 calls at 240 MHz with fixed operands and twiddle; about 0.704 microseconds per butterfly. Includes four widened products, two nearest-even divisions, validation, loop and sink.
- No FFT stages or twiddle generation are included. Q15 input storage is 8 bytes per complex value; outputs are two 8-byte wide complex values supplied by caller.

## Use and category

Category: fixed-point radix-2 FFT kernel. Useful inside a caller-managed Q15 FFT when one combined rounding per complex multiply is required and int32 output avoids premature saturation. It does not provide scaling, stage scheduling, twiddle generation, normalization or overflow growth management. Validate transform-wide headroom and scaling policy before use; floating-point DSP or a platform FFT may be simpler/faster.
