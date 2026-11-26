#ifndef SIGNOVA_SIGNOVA_FFT_BITREV_PAIRS_U32_H
#define SIGNOVA_SIGNOVA_FFT_BITREV_PAIRS_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Count unique swaps for in-place bit reversal of a radix-2 array size.
 * Accept positive power-of-two sizes; false on invalid size/null output. */
bool signova_fft_bitrev_pairs_u32(uint32_t size, uint32_t *pair_count);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FFT_BITREV_PAIRS_U32_H */
