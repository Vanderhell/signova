#ifndef SIGNOVA_SIGNOVA_FFT_LOG2_SIZE_U32_H
#define SIGNOVA_SIGNOVA_FFT_LOG2_SIZE_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Return k when size==2^k, size>0; size 1 gives k=0. */
bool signova_fft_log2_size_u32(uint32_t size, uint8_t *log2_size);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FFT_LOG2_SIZE_U32_H */
