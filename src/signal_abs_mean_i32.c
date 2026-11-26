#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool signova_signal_abs_mean_i32(const int32_t *samples, uint32_t count, uint32_t *mean)
{
    uint64_t sum = 0;
    uint32_t i;
    uint32_t quotient;
    uint32_t remainder;

    if (samples == NULL || mean == NULL || count == 0u) return false;
    for (i = 0; i < count; ++i) {
        const int32_t x = samples[i];
        const uint32_t magnitude = (x < 0) ? (uint32_t)(-(int64_t)x) : (uint32_t)x;
        sum += magnitude;
    }
    quotient = (uint32_t)(sum / count);
    remainder = (uint32_t)(sum % count);
    if ((uint64_t)remainder * 2u > count ||
        ((uint64_t)remainder * 2u == count && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    *mean = quotient;
    return true;
}
