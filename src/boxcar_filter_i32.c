#include <signova/signova_boxcar_filter_i32.h>
#include <stddef.h>
#include <stdint.h>
bool signova_boxcar_filter_i32(const int32_t *samples, uint8_t count, int32_t *output)
{
    int64_t sum = 0;
    uint64_t magnitude, quotient, remainder, twice_remainder;
    int64_t result;
    uint16_t i;
    if (samples == NULL || output == NULL || count == 0u) return false;
    for (i = 0u; i < count; ++i) sum += samples[i];
    magnitude = sum < 0 ? (uint64_t)(-sum) : (uint64_t)sum;
    quotient = magnitude / count;
    remainder = magnitude % count;
    twice_remainder = remainder * 2u;
    if (twice_remainder > count ||
        (twice_remainder == count && (quotient & 1u) != 0u)) ++quotient;
    result = sum < 0 ? -(int64_t)quotient : (int64_t)quotient;
    *output = (int32_t)result;
    return true;
}
