# ESP32-S3 device results

- Primitive: `rm_fft_is_valid_size_u32` (SPECIALIZED), checks nonzero radix-2 FFT lengths with `N != 0 && (N & (N - 1)) == 0`.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,483 bytes flash and 21,436 bytes globals.
- Three runs checked 115,705 sizes each against the Python predicate (347,115 comparisons total), with zero mismatches. Corpus exhaustively covered 0..65,535, all powers of two and adjacent values through bit 31, endpoints, and 50,000 seeded full-width sizes per run.
- Mean latency: 0.12838, 0.12963, and 0.12736 us. Maximum observed: 6,444, 4,306, and 4,148 cycles; maxima include interrupt/scheduling outliers and are not WCET guarantees.
- Compile, flash verification, and serial test passed. No runtime rejects beyond the expected false result for zero and non-powers-of-two.
- Useful in an FFT setup path validating a radix-2 plan before buffer indexing/allocation. Not a mixed-radix planner or memory-capacity validator; static configuration or a planner-specific check is preferable when it already establishes the invariant.
