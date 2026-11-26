#include <signova/signova_dds_step_to_freq_q.h>
#include <stddef.h>

bool signova_dds_step_to_freq_q(uint32_t step_q0_32, uint32_t sample_rate_hz,
                           uint32_t *frequency_q16)
{
    uint64_t product, quotient, remainder;
    if (frequency_q16 == NULL || step_q0_32 > UINT32_C(0x80000000)) return false;
    product = (uint64_t)step_q0_32 * sample_rate_hz;
    quotient = product >> 16;
    remainder = product & UINT64_C(0xFFFF);
    if (remainder > UINT64_C(0x8000) ||
        (remainder == UINT64_C(0x8000) && (quotient & 1u) != 0u)) ++quotient;
    if (quotient > UINT32_MAX) return false;
    *frequency_q16 = (uint32_t)quotient;
    return true;
}
