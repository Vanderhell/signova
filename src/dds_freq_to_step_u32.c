#include <signova/signova_dds_freq_to_step_u32.h>
#include <stddef.h>

bool signova_dds_freq_to_step_u32(uint32_t frequency_hz, uint32_t sample_rate_hz,
                             uint32_t *step)
{
    uint64_t numerator, quotient, remainder;
    if (step == NULL || sample_rate_hz == 0u ||
        (uint64_t)frequency_hz * 2u > sample_rate_hz) return false;
    numerator = (uint64_t)frequency_hz << 32;
    quotient = numerator / sample_rate_hz;
    remainder = numerator % sample_rate_hz;
    if (remainder > (uint64_t)sample_rate_hz - remainder ||
        (remainder == (uint64_t)sample_rate_hz - remainder && (quotient & 1u)))
        ++quotient;
    *step = (uint32_t)quotient;
    return true;
}
