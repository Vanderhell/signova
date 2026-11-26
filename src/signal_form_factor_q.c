#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static uint64_t isqrt_u64(uint64_t x)
{
    uint64_t bit = UINT64_C(1) << 62;
    uint64_t result = 0;
    while (bit > x) bit >>= 2;
    while (bit != 0u) {
        if (x >= result + bit) {
            x -= result + bit;
            result = (result >> 1) + bit;
        } else {
            result >>= 1;
        }
        bit >>= 2;
    }
    return result;
}

bool signova_signal_form_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16)
{
    uint64_t sum_abs = 0;
    uint64_t sum_sq = 0;
    uint64_t numerator;
    uint64_t denominator;
    uint64_t whole;
    uint64_t remainder;
    uint64_t fraction = 0;
    uint64_t ratio_q32;
    uint32_t i;
    unsigned bit;

    if (samples == NULL || q16_16 == NULL || count == 0u || count > 256u) return false;
    for (i = 0; i < count; ++i) {
        const int32_t x = samples[i];
        const uint32_t magnitude = (x < 0) ? (uint32_t)(-x) : (uint32_t)x;
        sum_abs += magnitude;
        sum_sq += (uint64_t)((int64_t)x * x);
    }
    if (sum_abs == 0u) return false;

    numerator = sum_sq * count;
    denominator = sum_abs * sum_abs;
    whole = numerator / denominator;
    remainder = numerator % denominator;
    ratio_q32 = whole << 32;
    for (bit = 0; bit < 32u; ++bit) {
        remainder <<= 1;
        fraction <<= 1;
        if (remainder >= denominator) {
            remainder -= denominator;
            fraction |= 1u;
        }
    }
    ratio_q32 = (whole << 32) | fraction;
    *q16_16 = (uint32_t)isqrt_u64(ratio_q32);
    return true;
}
