#include <signova/signova_fft_real_bins_u32.h>
#include <stddef.h>
bool signova_fft_real_bins_u32(uint32_t size, uint32_t *bin_count)
{
    if (bin_count == NULL || size == 0u) return false;
    *bin_count = size / 2u + 1u;
    return true;
}
