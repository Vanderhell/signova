#include <signova/signova_vibration_crest_q.h>
#include <stddef.h>

typedef struct signova_u128 {
    uint64_t high;
    uint64_t low;
} signova_u128;

static signova_u128 signova_mul_u64_u64(uint64_t a, uint64_t b)
{
    const uint64_t a_low = (uint32_t)a;
    const uint64_t a_high = a >> 32;
    const uint64_t b_low = (uint32_t)b;
    const uint64_t b_high = b >> 32;
    const uint64_t p0 = a_low * b_low;
    const uint64_t p1 = a_low * b_high;
    const uint64_t p2 = a_high * b_low;
    const uint64_t p3 = a_high * b_high;
    const uint64_t middle = (p0 >> 32) + (uint32_t)p1 + (uint32_t)p2;
    signova_u128 result;
    result.low = (middle << 32) | (uint32_t)p0;
    result.high = p3 + (p1 >> 32) + (p2 >> 32) + (middle >> 32);
    return result;
}

static bool signova_u128_le(signova_u128 a, signova_u128 b)
{
    return (a.high < b.high) || (a.high == b.high && a.low <= b.low);
}

bool signova_vibration_crest_q(const int16_t *samples, uint16_t count,
                          uint32_t *crest_q16_16)
{
    uint64_t sum_squares = 0u;
    uint32_t peak = 0u;
    uint32_t low = 0u;
    uint32_t high = UINT32_C(524289);
    uint16_t i;
    uint64_t rhs_base;
    signova_u128 rhs;

    if (samples == NULL || crest_q16_16 == NULL || count == 0u || count > 64u)
        return false;

    for (i = 0u; i < count; ++i) {
        const int32_t value = samples[i];
        const uint32_t magnitude = value < 0
            ? (uint32_t)(-value) : (uint32_t)value;
        const uint64_t square = (uint64_t)magnitude * magnitude;
        sum_squares += square;
        if (magnitude > peak) peak = magnitude;
    }
    if (peak == 0u) return false;

    /* q^2 * sum_squares <= peak^2 * count * 2^32. */
    rhs_base = (uint64_t)peak * peak * count;
    rhs.low = rhs_base << 32;
    rhs.high = rhs_base >> 32;
    while (low + 1u < high) {
        const uint32_t middle = low + (high - low) / 2u;
        const uint64_t square = (uint64_t)middle * middle;
        const signova_u128 lhs = signova_mul_u64_u64(square, sum_squares);
        if (signova_u128_le(lhs, rhs)) low = middle;
        else high = middle;
    }
    *crest_q16_16 = low;
    return true;
}
