#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool signova_signal_dc_offset_i32(const int32_t *samples, uint32_t count, int32_t *offset)
{
    int64_t sum = 0;
    int64_t quotient;
    int64_t remainder;
    uint32_t i;
    if (samples == NULL || offset == NULL || count == 0u) return false;
    for (i = 0; i < count; ++i) sum += samples[i];
    quotient = sum / (int64_t)count;
    remainder = sum % (int64_t)count;
    if (remainder < 0) remainder = -remainder;
    if ((uint64_t)remainder * 2u > count ||
        ((uint64_t)remainder * 2u == count && quotient % 2 != 0)) {
        quotient += sum < 0 ? -1 : 1;
    }
    *offset = (int32_t)quotient;
    return true;
}
