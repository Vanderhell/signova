#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static uint64_t isqrt_u64(uint64_t x)
{
    uint64_t bit = UINT64_C(1) << 62, r = 0;
    while (bit > x) bit >>= 2;
    while (bit != 0u) {
        if (x >= r + bit) { x -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}

bool signova_signal_clearance_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16)
{
    uint64_t root_sum = 0, peak = 0, mean_root, denominator, rem, fraction = 0;
    uint32_t i;
    unsigned bit;
    if (samples == NULL || q16_16 == NULL || count == 0u || count > 64u) return false;
    for (i = 0; i < count; ++i) {
        const int32_t x = samples[i];
        const uint32_t mag = x < 0 ? (uint32_t)(-x) : (uint32_t)x;
        const uint64_t root = isqrt_u64((uint64_t)mag << 32);
        if (mag > peak) peak = mag;
        root_sum += root;
    }
    if (peak == 0u) return false;
    mean_root = root_sum / count;
    denominator = mean_root * mean_root;
    rem = peak;
    for (bit = 0; bit < 48u; ++bit) {
        rem <<= 1;
        fraction <<= 1;
        if (rem >= denominator) { rem -= denominator; fraction |= 1u; }
    }
    *q16_16 = (uint32_t)fraction;
    return true;
}
