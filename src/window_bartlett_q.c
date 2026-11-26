#include <signova/signova_window_bartlett_q.h>

#include <limits.h>

bool signova_window_bartlett_q(uint32_t index, uint32_t length,
                          uint8_t fractional_bits, int32_t *weight_q)
{
    uint32_t distance;
    uint64_t numerator;
    uint64_t denominator;
    uint64_t quotient;
    uint64_t remainder;
    uint64_t scale;

    if (weight_q == 0 || length == 0u || index >= length ||
        fractional_bits > 30u) {
        return false;
    }

    if (length == 1u) {
        *weight_q = 0;
        return true;
    }

    distance = (index < length - 1u - index)
                   ? index
                   : length - 1u - index;
    scale = UINT64_C(1) << fractional_bits;
    numerator = UINT64_C(2) * (uint64_t)distance * scale;
    denominator = (uint64_t)length - 1u;
    quotient = numerator / denominator;
    remainder = numerator % denominator;

    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    if (quotient > (uint64_t)INT32_MAX) {
        return false;
    }

    *weight_q = (int32_t)quotient;
    return true;
}
