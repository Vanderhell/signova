#include <signova/signova_amplitude_modulation_depth_q16_16.h>

bool signova_amplitude_modulation_depth_q16_16(uint32_t low, uint32_t high,
                                          uint32_t *depth_q16_16)
{
    uint64_t numerator, denominator, scaled, quotient, remainder;
    if (depth_q16_16 == 0 || low > high || high == 0u) return false;
    numerator = (uint64_t)(high - low) << 16;
    denominator = (uint64_t)high + low;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    scaled = quotient;
    *depth_q16_16 = (uint32_t)scaled;
    return true;
}
