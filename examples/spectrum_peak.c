#include <stdint.h>
#include <signova/signova_spectrum_peak_bin_u32.h>

int main(void)
{
    const uint32_t bins[] = { 1u, 7u, 3u };
    uint32_t index = 0u;
    if (!signova_spectrum_peak_bin_u32(bins, 3u, &index)) return 1;
    return index == 1u ? 0 : 1;
}
