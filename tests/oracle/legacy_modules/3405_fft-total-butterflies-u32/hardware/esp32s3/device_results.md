# ESP32-S3 device results

- Primitive: `rm_fft_total_butterflies_u32` (SPECIALIZED), returns `(N/2)*log2(N)` for positive power-of-two N when the count fits uint32.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,587 bytes flash and 21,436 bytes globals.
- Three runs checked 115,717 size/output-pointer cases each (347,151 total), with exact agreement against an independent Python integer oracle. Corpus included exhaustive sizes 0..65,535, powers-of-two and adjacent values through bit 31, 50,000 seeded full-width values/run, and explicit 2^27..2^31 overflow transitions. Null output pointers and unchanged sentinel output on failure were checked.
- Mean latency: 0.13632, 0.13431, and 0.13357 us. Maximum observed: 4,603, 4,408, and 4,342 cycles; these maxima may include interrupts and are not WCET guarantees.
- Compile, flash verification, and device comparisons passed. The largest representable FFT size in the tested power-of-two domain is 2^28; 2^29 and above correctly fail due to output overflow.
- Useful for estimating radix-2 FFT operation count for diagnostics or admission budgeting. It is unnecessary when the FFT plan already stores its stage count and butterfly total; the arithmetic cost is tiny relative to running an FFT.
