#include <signova/signova_spectrum_peak_bin_u32.h>
#include <stddef.h>

bool signova_spectrum_peak_bin_u32(const uint32_t *bins, uint32_t count,
                              uint32_t *peak_index)
{
    uint32_t i, best;
    if (bins == NULL || peak_index == NULL || count == 0u) return false;
    best = 0u;
    for (i = 1u; i < count; ++i)
        if (bins[i] > bins[best]) best = i;
    *peak_index = best;
    return true;
}
