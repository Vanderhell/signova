#ifndef RM_FFT_BITREV_PAIRS_U32_H
#define RM_FFT_BITREV_PAIRS_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Count unique swaps for in-place bit reversal of a radix-2 array size.
 * Accept positive power-of-two sizes; false on invalid size/null output. */
bool pc_fft_bitrev_pairs_u32(uint32_t size, uint32_t *pair_count);
#endif
