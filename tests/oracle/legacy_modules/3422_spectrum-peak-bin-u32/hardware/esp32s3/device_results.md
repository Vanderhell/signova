# ESP32-S3 device results

- Primitive: `rm_spectrum_peak_bin_u32` (SPECIALIZED), returns the lowest index holding the maximum uint32 value in a nonempty spectrum array.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness uses a static 4096-element buffer; globals: 37,820 bytes; flash: 278,635 bytes.
- Three runs checked 1,800 arrays each (5,400 array comparisons total), plus four invalid pointer/count calls per run, with exact agreement against Python `max` plus first-index selection. Arrays ranged from 1 to 4096 elements and included all-equal, ascending, first/last/tied maxima, uint32 extremes, and 500 seeded random arrays per run. Invalid calls preserved the output sentinel.
- Mean measured function latency across the mixed corpus: 46.974, 47.020, and 46.991 us/call. Maximum observed: 65,716, 66,628, and 66,630 cycles (about 274–278 us at 240 MHz), dominated by scans of long arrays. These observed maxima are not WCET bounds.
- Compile, flash verification, and device comparisons passed. Results reflect O(count) scanning; the single mean is workload-dependent and should not be treated as a fixed latency for all array sizes.
- Useful for small/medium real-FFT magnitude or power arrays where deterministic lowest-index tie handling is wanted. Not useful when a DSP library already reports the peak, for streaming arrays too large for the caller's available memory, or when an approximate/threshold peak is sufficient. This primitive scans values but does not compute spectral magnitudes.
