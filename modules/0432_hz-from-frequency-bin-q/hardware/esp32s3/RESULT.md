# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified the image hash.
- Full sketch plus `rm_edge_frequency_q` dependency: 310,804 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680), including runtime and harness.

## On-device checks

- PASS 264,192 exhaustive cases across every bin for transform lengths 1..128 and sample rates 1..32.
- PASS exact half-Q16 ties at 0.5, 1.5 and 2.5 output units, plus maximum full-width top-bin case.
- PASS zero sample rate/transform length, bin==N and null output with failure atomicity.
- PASS 1,000,000 seeded full-width bin/rate/length cases against an independent quotient decomposition that first divides the sample rate by N, then scales the remainder. This avoids constructing the >64-bit `bin*fs*65536` oracle numerator.
- PASS 250,000 deterministic full-width cases replayed twice with matching hashes.
- Final serial marker: `RMDEVICE|PASS|checks=1264196|million_random=1000000|replay=250000x2`.

## Speed

- Common audio case (bin 512, 48 kHz sample rate, N=1024): average 270.27 cycles/call (270.26..270.29), about 1.126 microseconds.
- Full-width top-bin case: average 404.95 cycles/call (404.94..404.97), about 1.687 microseconds.
- Ten batches of 50,000 calls at 240 MHz. Includes range checks and arithmetic; first case uses the checked 32-bit edge-frequency composition, second uses full-width arithmetic.

## Use and category

Category: DSP bin-center frequency conversion. Useful for reporting or processing the center frequency of a DFT bin in Q16.16 Hz when sample rate and transform length may use the full uint32 domain. The result is unsigned Q16.16 and remains far below uint64 range. For common audio values, the simpler `rm_edge_frequency_q` composition may suffice; this specialized helper costs more in the wide path. It does not apply real-spectrum mirroring or account for bin bandwidth/leakage.
