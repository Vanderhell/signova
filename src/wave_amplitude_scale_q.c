#include <signova/signova_wave_amplitude_scale_q.h>
#include <limits.h>
#include <stddef.h>

bool signova_experiment_wave_amplitude_scale_q(int32_t sample,
                                          int32_t gain_q16_16,
                                          int32_t *scaled_sample)
{
    int64_t product, result;
    uint64_t magnitude, quotient;
    uint32_t remainder;
    if (scaled_sample == NULL) return false;
    product = (int64_t)sample * gain_q16_16;
    magnitude = product < 0 ? (uint64_t)(-product) : (uint64_t)product;
    quotient = magnitude >> 16u;
    remainder = (uint32_t)(magnitude & UINT64_C(0xffff));
    if (remainder > UINT32_C(0x8000) ||
        (remainder == UINT32_C(0x8000) && (quotient & 1u) != 0u)) ++quotient;
    result = product < 0 ? -(int64_t)quotient : (int64_t)quotient;
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *scaled_sample = (int32_t)result;
    return true;
}
