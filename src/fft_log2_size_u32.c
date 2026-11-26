#include <signova/signova_fft_log2_size_u32.h>
#include <stddef.h>

bool signova_fft_log2_size_u32(uint32_t size, uint8_t *log2_size)
{
    uint8_t exponent = 0u;
    if (log2_size == NULL || size == 0u || (size & (size - 1u)) != 0u)
        return false;
    while (size > 1u) {
        size >>= 1u;
        ++exponent;
    }
    *log2_size = exponent;
    return true;
}
