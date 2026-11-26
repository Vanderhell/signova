# ESP32-S3 device results

- Primitive: `rm_fft_real_bins_u32` (SPECIALIZED), computes `floor(N/2)+1` unique nonnegative-frequency bins for a nonzero real-input DFT size.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,551 bytes flash and 21,436 bytes globals.
- Three runs checked 115,556 size/output-pointer cases each (346,668 total), exactly matching Python integer division. Corpus covered all sizes 0..65,535, odd/even transitions, uint32 endpoints and seeded full-width values, plus null pointers and unchanged sentinels on failure.
- Mean latency: 0.12947, 0.12706, and 0.12572 us. Maximum observed: 4,637, 4,344, and 7,350 cycles; maxima may include interrupt/scheduling outliers and are not WCET bounds.
- Compile, flash verification, and device comparisons passed.
- Useful for real-input FFT buffer planning where storage needs one-sided bins. Not applicable to complex-input transforms; a backend planner may already provide this metadata, making a separate call unnecessary.
