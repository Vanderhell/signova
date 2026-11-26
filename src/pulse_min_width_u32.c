#include <stddef.h>
#include <signova/signova_pulse_min_width_u32.h>

bool signova_pulse_min_width_u32(const uint32_t *widths, size_t count,
                            uint32_t *minimum)
{
    size_t i;
    uint32_t result;
    if (widths == NULL || count == 0u || minimum == NULL) return false;
    result = widths[0];
    for (i = 1u; i < count; ++i) {
        if (widths[i] < result) result = widths[i];
    }
    *minimum = result;
    return true;
}
