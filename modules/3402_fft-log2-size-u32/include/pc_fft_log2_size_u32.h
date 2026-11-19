#ifndef RM_FFT_LOG2_SIZE_U32_H
#define RM_FFT_LOG2_SIZE_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Return k when size==2^k, size>0; size 1 gives k=0. */
bool pc_fft_log2_size_u32(uint32_t size, uint8_t *log2_size);
#endif
