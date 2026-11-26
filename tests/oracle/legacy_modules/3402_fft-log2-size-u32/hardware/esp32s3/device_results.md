# ESP32-S3 device results

- Primitive: `rm_fft_log2_size_u32` (SPECIALIZED), returns k for a valid nonzero radix-2 size N=2^k, with N=1 mapping to zero.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,543 bytes flash and 21,436 bytes globals.
- Three runs checked 115,711 size/output-pointer cases each (347,133 total), with zero mismatches against Python integer `bit_length()-1` semantics. This includes exhaustive sizes 0..65,535, boundary and power-of-two neighbors through bit 31, 50,000 seeded uint32 values per run, and null-output-pointer cases. Sentinel output remained unchanged on every failure.
- Mean latency: 0.12789, 0.12654, and 0.12678 us. Maximum observed: 3,714, 4,145, and 4,140 cycles; these maxima include possible interrupt/scheduling outliers and are not WCET guarantees.
- Compile, flash verification, and device comparisons passed.
- Useful in radix-2 FFT configuration when stage count is required from a runtime size. A compiler intrinsic/lookup table may be faster on a specific target; a planner may already compute and validate the exponent, making a separate call redundant.
