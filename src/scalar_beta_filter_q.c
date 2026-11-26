#include <signova/signova_scalar_beta_filter_q.h>
#include <stddef.h>

bool signova_scalar_beta_filter_q(int32_t predicted_velocity_q16_16,
                             int32_t predicted_position_q16_16,
                             int32_t measured_position_q16_16,
                             uint32_t beta_q16_16,
                             uint32_t interval_q16_16,
                             int32_t *updated_velocity_q16_16)
{
    int64_t innovation, numerator, correction, result;
    uint64_t magnitude, denominator, quotient, remainder;
    if (updated_velocity_q16_16 == NULL || beta_q16_16 > 65536u ||
        interval_q16_16 == 0u) return false;
    innovation = (int64_t)measured_position_q16_16 -
                 (int64_t)predicted_position_q16_16;
    numerator = innovation * (int64_t)beta_q16_16;
    magnitude = numerator < 0 ? (uint64_t)(-numerator) : (uint64_t)numerator;
    denominator = interval_q16_16;
    quotient = magnitude / denominator;
    remainder = magnitude % denominator;
    if (remainder > denominator / 2u ||
        ((denominator & 1u) == 0u && remainder == denominator / 2u &&
         (quotient & 1u) != 0u)) ++quotient;
    correction = numerator < 0 ? -(int64_t)quotient : (int64_t)quotient;
    result = (int64_t)predicted_velocity_q16_16 + correction;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *updated_velocity_q16_16 = (int32_t)result;
    return true;
}
