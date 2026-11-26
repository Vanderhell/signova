#ifndef SIGNOVA_SIGNOVA_FFT_TOTAL_BUTTERFLIES_U32_H
#define SIGNOVA_SIGNOVA_FFT_TOTAL_BUTTERFLIES_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Count total radix-2 butterflies for positive power-of-two size.
 * Returns false for invalid size or count > UINT32_MAX. */
bool signova_fft_total_butterflies_u32(uint32_t size, uint32_t *butterflies);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FFT_TOTAL_BUTTERFLIES_U32_H */
