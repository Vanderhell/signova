#include <signova/signova_fft_bitrev_pairs_u32.h>
#include <stddef.h>

bool signova_fft_bitrev_pairs_u32(uint32_t size, uint32_t *pair_count)
{
    uint8_t width = 0u;
    uint32_t n;
    uint64_t fixed;
    if (pair_count == NULL || size == 0u || (size & (size - 1u)) != 0u)
        return false;
    n = size;
    while (n > 1u) { n >>= 1u; ++width; }
    fixed = UINT64_C(1) << ((width + 1u) / 2u);
    *pair_count = (uint32_t)(((uint64_t)size - fixed) / 2u);
    return true;
}
