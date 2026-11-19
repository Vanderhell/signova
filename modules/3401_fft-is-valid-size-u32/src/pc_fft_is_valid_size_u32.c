#include "pc_fft_is_valid_size_u32.h"
bool pc_fft_is_valid_size_u32(uint32_t size)
{
    return size != 0u && (size & (size - 1u)) == 0u;
}
