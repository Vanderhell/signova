# ESP32-S3 device results

- Primitive: `rm_fft_bitrev_pairs_u32` (SPECIALIZED), counts unique index swaps for in-place bit-reversal of a positive radix-2 array.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,619 bytes flash and 21,436 bytes globals.
- Three runs checked 115,716 size/output-pointer cases each (347,148 total), with exact agreement against a Python oracle. For sizes up to 4096 the oracle enumerates bit-reversed indices and counts `reverse(i)>i`; larger valid powers use the independently derived fixed-point count. Corpus covered every size 0..65,535, all power-of-two neighbors through bit 31, seeded full-width uint32 values, and null pointers; failure left the sentinel unchanged.
- Mean latency: 0.13518, 0.13803, and 0.13156 us. Maximum observed: 4,340, 4,339, and 4,342 cycles; maxima can include interrupt/scheduling outliers and are not WCET guarantees.
- Compile, flash verification, and on-device differential checks passed.
- Useful when sizing or reporting the work for an in-place radix-2 bit-reversal pass. It does not perform the permutation; for fixed FFT sizes, precomputed plan metadata removes this call, and out-of-place algorithms do not need swap-pair counts.
