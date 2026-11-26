# ESP32-S3 device results

- Primitive: `rm_dds_freq_to_step_u32` (SPECIALIZED), convert frequency/sample rate to a Q0.32 turns-per-sample DDS phase increment, nearest-even.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,579 bytes flash and 21,436 bytes globals.
- Three runs each checked 35,166 frequency/rate pairs (105,498 total) against independent Python exact integer quotient/remainder rounding. All results and unchanged failure sentinels matched. Each run rejected 22,504 zero-rate or above-Nyquist cases.
- Corpus included f=0, exact Nyquist, one-above-Nyquist, small-rate edge grids, common audio sampling rates, uint32 endpoints, all f/r pairs for even rates 2..198, and 30,000 seeded full-width pairs per run.
- Mean latency was 0.5319, 0.5327, and 0.5203 us; maximum observed 4,440, 6,880, and 4,822 cycles (interrupt/scheduling outliers). The 64-bit quotient/remainder dominates.
- Arduino/Xtensa compile/upload passed. Existing host research includes arbitrary-precision oracle and boundary coverage; compiler/sanitizer availability remains as stated in the experiment.
- Useful for low-rate DDS setup/configuration, especially when phase accumulator width and Nyquist policy need a reusable contract. Not a per-sample waveform operation. Hardware timers/oscillators or a specialized reciprocal for fixed rates may be cheaper.
