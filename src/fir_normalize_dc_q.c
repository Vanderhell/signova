#include <signova/signova_fir_normalize_dc_q.h>

#include "internal/fir_gain_dc_q.h"

#include <limits.h>
#include <stddef.h>

static uint64_t abs_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-(value + 1)) + 1u : (uint64_t)value;
}

static bool normalize_one(int32_t coefficient, int64_t dc_sum,
                          uint32_t fractional_bits, int32_t *result)
{
    const int64_t scale = (int64_t)(UINT64_C(1) << fractional_bits);
    const int64_t numerator = (int64_t)coefficient * scale;
    const bool negative = (numerator < 0) != (dc_sum < 0);
    const uint64_t numerator_abs = abs_i64(numerator);
    const uint64_t denominator_abs = abs_i64(dc_sum);
    uint64_t quotient = numerator_abs / denominator_abs;
    const uint64_t remainder = numerator_abs % denominator_abs;
    const uint64_t twice_remainder = remainder * 2u;
    if (twice_remainder > denominator_abs ||
        (twice_remainder == denominator_abs && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    if (negative) {
        if (quotient > UINT64_C(2147483648)) return false;
        *result = quotient == UINT64_C(2147483648) ? INT32_MIN :
                  (int32_t)(-(int64_t)quotient);
    } else {
        if (quotient > INT32_MAX) return false;
        *result = (int32_t)quotient;
    }
    return true;
}

bool signova_fir_normalize_dc_q(const int32_t *coefficients, uint32_t count,
                           uint32_t fractional_bits, int32_t *normalized)
{
    int64_t dc_sum;
    uint32_t i;
    int32_t value;
    if (coefficients == NULL || normalized == NULL || count == 0u ||
        fractional_bits > 31u ||
        !signova_internal_fir_gain_dc_q(coefficients, count, &dc_sum) || dc_sum == 0) {
        return false;
    }
    for (i = 0u; i < count; ++i) {
        if (!normalize_one(coefficients[i], dc_sum, fractional_bits, &value))
            return false;
    }
    for (i = 0u; i < count; ++i) {
        (void)normalize_one(coefficients[i], dc_sum, fractional_bits, &value);
        normalized[i] = value;
    }
    return true;
}

