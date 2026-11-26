#include <signova/signova_ac_peak_q15_experiment.h>

#include <stddef.h>

bool signova_ac_peak_q15_experiment(const int16_t *samples, uint16_t count,
                               uint32_t *peak_q15)
{
    int64_t sum = 0;
    uint64_t maximum_numerator = 0u;
    uint64_t quotient;
    uint64_t remainder;
    uint16_t i;

    if (samples == NULL || peak_q15 == NULL || count == 0u || count > 256u) {
        return false;
    }

    for (i = 0u; i < count; ++i) {
        sum += samples[i];
    }

    for (i = 0u; i < count; ++i) {
        int64_t deviation_numerator = (int64_t)count * samples[i] - sum;
        uint64_t magnitude = deviation_numerator < 0
            ? (uint64_t)(-deviation_numerator)
            : (uint64_t)deviation_numerator;
        if (magnitude > maximum_numerator) {
            maximum_numerator = magnitude;
        }
    }

    quotient = maximum_numerator / count;
    remainder = maximum_numerator % count;
    if (remainder > (uint64_t)count - remainder ||
        (remainder == (uint64_t)count - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }

    *peak_q15 = (uint32_t)quotient;
    return true;
}
