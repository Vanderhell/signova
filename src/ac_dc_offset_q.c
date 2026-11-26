#include <signova/signova_ac_dc_offset_q15_experiment.h>

#include <stddef.h>

bool signova_ac_dc_offset_q15_experiment(const int16_t *samples, uint16_t count,
                                    int32_t *offset_q15)
{
    int64_t sum = 0;
    uint64_t magnitude, quotient, remainder;
    int64_t rounded;
    uint16_t i;

    if (samples == NULL || offset_q15 == NULL || count == 0u || count > 256u) {
        return false;
    }
    for (i = 0u; i < count; ++i) {
        sum += samples[i];
    }

    magnitude = sum < 0 ? (uint64_t)(-sum) : (uint64_t)sum;
    quotient = magnitude / count;
    remainder = magnitude % count;
    if (remainder > (uint64_t)count - remainder ||
        (remainder == (uint64_t)count - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    rounded = sum < 0 ? -(int64_t)quotient : (int64_t)quotient;
    *offset_q15 = (int32_t)rounded;
    return true;
}
