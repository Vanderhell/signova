#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool signova_signal_impulse_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16)
{
    uint32_t peak = 0;
    uint64_t sum = 0;
    uint32_t i;
    if (samples == NULL || q16_16 == NULL || count == 0u || count > 256u) return false;
    for (i = 0; i < count; ++i) {
        const int32_t x = samples[i];
        const uint32_t magnitude = (x < 0) ? (uint32_t)(-x) : (uint32_t)x;
        if (magnitude > peak) peak = magnitude;
        sum += magnitude;
    }
    if (sum == 0u) return false;
    *q16_16 = (uint32_t)(((uint64_t)peak * count << 16) / sum);
    return true;
}
