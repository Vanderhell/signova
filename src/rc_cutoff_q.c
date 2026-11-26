#include <signova/signova_rc_cutoff_q.h>
#include <stddef.h>

bool signova_rc_cutoff_q(uint32_t resistance_ohm, uint32_t capacitance_nf,
                    uint32_t *cutoff_hz_q16_16)
{
    const uint64_t numerator = UINT64_C(10430378350470);
    uint64_t denominator, quotient, remainder;
    if (cutoff_hz_q16_16 == NULL || resistance_ohm == 0u || capacitance_nf == 0u)
        return false;
    denominator = (uint64_t)resistance_ohm * (uint64_t)capacitance_nf;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    if (quotient > UINT32_MAX) return false;
    *cutoff_hz_q16_16 = (uint32_t)quotient;
    return true;
}
