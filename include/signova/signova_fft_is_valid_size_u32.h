#ifndef SIGNOVA_SIGNOVA_FFT_IS_VALID_SIZE_U32_H
#define SIGNOVA_SIGNOVA_FFT_IS_VALID_SIZE_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Return whether size is a positive power of two for radix-2 FFTs. */
bool signova_fft_is_valid_size_u32(uint32_t size);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FFT_IS_VALID_SIZE_U32_H */
