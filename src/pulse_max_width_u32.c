#include <stddef.h>
#include <signova/signova_pulse_max_width_u32.h>

bool signova_pulse_max_width_u32(const uint32_t *widths, size_t count,
                            uint32_t *maximum)
{
    size_t i;
    uint32_t result;
    if (widths == NULL || count == 0u || maximum == NULL) return false;
    result = widths[0];
    for (i = 1u; i < count; ++i) {
        if (widths[i] > result) result = widths[i];
    }
    *maximum = result;
    return true;
}
