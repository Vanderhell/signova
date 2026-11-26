# ESP32-S3 device results

- Primitive: `rm_fft_hz_bin_q` (SPECIALIZED), maps Hz to a full-spectrum FFT-bin coordinate in unsigned Q16 with nearest/ties-to-even rounding.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,675 bytes flash and 21,436 bytes globals.
- Three runs checked 113,994 frequency/rate/length/output-pointer tuples each (341,982 total), with exact agreement against a Python integer quotient/remainder oracle. Coverage includes common audio/sample rates, FFT lengths, invalid zero/Nyquist inputs, full-width random triples, output overflow, null pointers, and 33,023 exact half-Q16 tie cases (odd f and N under sample rate 2^17) across even and odd quotient parity.
- Mean latency: 0.94722, 0.94520, and 0.95683 us. Maximum observed: 7,369, 4,743, and 7,342 cycles; maxima may include interrupt/scheduling outliers and are not WCET guarantees.
- Compile, flash verification, and device differential checks passed. Runtime cost reflects 64-bit quotient/remainder arithmetic and is much higher than the simple size predicates in this series.
- Useful when a runtime frequency must map exactly to a fractional bin coordinate for a full-complex FFT. It is unnecessary for fixed-frequency bins or when a library already supplies mapping; a float computation may be simpler if bit-exact Q16 agreement is not required. The API rejects frequencies at or above sample rate rather than wrapping or folding them.
