#ifndef RM_FFT_REAL_BINS_U32_H
#define RM_FFT_REAL_BINS_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Number of unique nonnegative-frequency bins for a real-input N-point DFT,
 * including DC and Nyquist when present. N must be nonzero. */
bool pc_fft_real_bins_u32(uint32_t size, uint32_t *bin_count);
#endif
