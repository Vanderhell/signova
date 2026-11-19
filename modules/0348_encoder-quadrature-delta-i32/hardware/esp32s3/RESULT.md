# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified image hash.
- Full sketch: 310,568 bytes flash (23% of 1,310,720), 22,184 bytes globals (6% of 327,680), including runtime and harness.

## On-device checks

- PASS exhaustive 16 previous/current pairs in the legal 0..3 state domain against a sequence-based oracle, including same-state no-op and impossible two-bit jumps.
- PASS invalid wide values (4, UINT32_MAX) and null output; failure leaves output unchanged.
- PASS declared positive Gray cycle `00→01→11→10→00` gives +4 and reverse cycle gives −4, net zero.
- PASS 1,000,000 seeded full-width uint32 input pairs against independent sequence oracle.
- PASS 2,000,000 stateful encoder transitions: 1,000,000 forward transitions and 1,000,000 reverse transitions, net count returns to zero.
- PASS 500,000 constant-memory deterministic replay pairs with matching rolling hashes.
- Final serial marker: `RMDEVICE|PASS|checks=1000016|million_random=1000000|longrun=2000000|stable_replay=500000`.
- The first benchmark harness draft generated illegal two-bit jumps and correctly received rejection. The benchmark was corrected to generate only adjacent Gray states or holds; the complete final device run passed.

## Speed

- Average 98.48 cycles/call; batch averages 98.48..98.50 cycles.
- Ten batches of 100,000 valid transitions at 240 MHz, including xorshift generation, selecting adjacent sequence states, function call, loop and sink. About 0.410 microseconds/call in this harness. GPIO interrupt capture, debounce and counter update are outside this measurement.

## Use and category

Category: incremental quadrature encoder decoding. Useful when firmware samples AB states and wants a signed ±1 transition while rejecting impossible two-bit state changes. Caller must define pin-to-bit order, sample fast enough to observe transitions and handle invalid-transition diagnostics. Hardware encoder peripherals or interrupt-driven counters are preferable when available; this function does not debounce or maintain position state.
