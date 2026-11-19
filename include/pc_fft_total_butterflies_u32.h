#ifndef RM_FFT_TOTAL_BUTTERFLIES_U32_H
#define RM_FFT_TOTAL_BUTTERFLIES_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Count total radix-2 butterflies for positive power-of-two size.
 * Returns false for invalid size or count > UINT32_MAX. */
bool pc_fft_total_butterflies_u32(uint32_t size, uint32_t *butterflies);
#endif
