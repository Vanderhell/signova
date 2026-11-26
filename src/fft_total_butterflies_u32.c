#include <signova/signova_fft_total_butterflies_u32.h>
#include <stddef.h>

bool signova_fft_total_butterflies_u32(uint32_t size, uint32_t *butterflies)
{
    uint32_t n, stages = 0u;
    uint64_t total;
    if (butterflies == NULL || size == 0u || (size & (size - 1u)) != 0u)
        return false;
    n = size;
    while (n > 1u) { n >>= 1u; ++stages; }
    total = ((uint64_t)size / 2u) * stages;
    if (total > UINT32_MAX) return false;
    *butterflies = (uint32_t)total;
    return true;
}
