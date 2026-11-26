#ifndef RM_FFT_IS_VALID_SIZE_U32_H
#define RM_FFT_IS_VALID_SIZE_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Return whether size is a positive power of two for radix-2 FFTs. */
bool pc_fft_is_valid_size_u32(uint32_t size);
#endif
