# ESP32-S3 device results

- Primitive: `rm_dds_step_to_freq_q` (SPECIALIZED), convert a Nyquist-limited Q0.32 DDS increment and sample rate to unsigned Q16 Hz using nearest-even rounding.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,551 bytes flash and 21,436 bytes globals.
- Three runs each checked 40,173 step/rate pairs (120,519 total) against Python arbitrary-precision integer arithmetic. All outputs and unchanged failure sentinels matched; each run rejected 30,387 steps above Nyquist or unrepresentable results.
- Corpus includes step 0, Nyquist and adjacent/out-of-range values, zero and common sample rates, 10,000 realistic 8–192 kHz rates per run, 20,000 seeded full-width rates, and explicitly constructed exact half-way product remainders plus adjacent steps.
- Mean latency was 0.1822, 0.1770, and 0.1807 us; maximum observed 4,339, 4,349, and 4,414 cycles (interrupt/scheduling outliers). The calculation is multiply, shift and tie-even rounding, without division.
- Arduino/Xtensa compile/upload passed. Existing host validation records 200,042 differential cases and strict GCC/Clang/clang-cl compiles.
- Useful for low-rate DDS frequency readback/diagnostics. Not a per-sample operation; the output is unsigned Q16 Hz and can fail for high rate/step combinations even when the step itself is Nyquist-valid.
