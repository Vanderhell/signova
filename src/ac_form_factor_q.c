#include <signova/signova_ac_form_factor_q_experiment.h>

static uint32_t isqrt_u64(uint64_t value)
{
    uint64_t bit = UINT64_C(1) << 62;
    uint64_t root = 0;
    while (bit > value) bit >>= 2;
    while (bit != 0) {
        if (value >= root + bit) {
            value -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    return (uint32_t)root;
}

bool signova_ac_form_factor_q_experiment(const int16_t *samples, uint16_t count,
                                    uint32_t *out_q16)
{
    int64_t sum = 0;
    uint64_t deviations_sq = 0;
    uint64_t deviations_abs = 0;
    uint64_t numerator;
    uint64_t denominator;
    uint64_t quotient;
    uint64_t remainder;
    uint32_t i;
    uint64_t q32;

    if ((samples == 0) || (out_q16 == 0) || (count == 0) || (count > 256))
        return false;
    for (i = 0; i < count; ++i) sum += samples[i];
    for (i = 0; i < count; ++i) {
        const int64_t d = (int64_t)count * samples[i] - sum;
        const uint64_t magnitude = (uint64_t)(d < 0 ? -d : d);
        deviations_abs += magnitude;
        deviations_sq += magnitude * magnitude;
    }
    if (deviations_abs == 0) return false;

    numerator = (uint64_t)count * deviations_sq;
    denominator = deviations_abs * deviations_abs;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    q32 = quotient;
    for (i = 0; i < 32; ++i) {
        remainder <<= 1;
        q32 <<= 1;
        if (remainder >= denominator) {
            remainder -= denominator;
            q32 |= 1u;
        }
    }
    *out_q16 = isqrt_u64(q32);
    return true;
}
