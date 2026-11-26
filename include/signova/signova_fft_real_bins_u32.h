#ifndef SIGNOVA_SIGNOVA_FFT_REAL_BINS_U32_H
#define SIGNOVA_SIGNOVA_FFT_REAL_BINS_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Number of unique nonnegative-frequency bins for a real-input N-point DFT,
 * including DC and Nyquist when present. N must be nonzero. */
bool signova_fft_real_bins_u32(uint32_t size, uint32_t *bin_count);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FFT_REAL_BINS_U32_H */
