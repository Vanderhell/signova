#include <signova/signova_lc_resonance_q.h>
#include <stddef.h>

static uint64_t isqrt_u64(uint64_t value)
{
    uint64_t result = 0u;
    uint64_t bit = UINT64_C(1) << 62;
    while (bit > value) bit >>= 2;
    while (bit != 0u) {
        if (value >= result + bit) {
            value -= result + bit;
            result = (result >> 1) + bit;
        } else {
            result >>= 1;
        }
        bit >>= 2;
    }
    return result;
}

bool signova_lc_resonance_q(uint32_t inductance_mH, uint32_t capacitance_uF,
                       uint32_t *frequency_hz_q16_16)
{
    const uint64_t scaled_one = UINT64_C(4294967296000000000);
    const uint64_t inv_2pi_q30 = UINT64_C(170891319);
    uint64_t product, ratio_q32, root_q16, numerator, quotient, remainder;
    if (frequency_hz_q16_16 == NULL || inductance_mH == 0u || capacitance_uF == 0u)
        return false;
    product = (uint64_t)inductance_mH * (uint64_t)capacitance_uF;
    ratio_q32 = scaled_one / product;
    root_q16 = isqrt_u64(ratio_q32);
    numerator = root_q16 * inv_2pi_q30;
    quotient = numerator >> 30;
    remainder = numerator & ((UINT64_C(1) << 30) - 1u);
    if (remainder > (UINT64_C(1) << 29) ||
        (remainder == (UINT64_C(1) << 29) && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    if (quotient > UINT32_MAX) return false;
    *frequency_hz_q16_16 = (uint32_t)quotient;
    return true;
}
