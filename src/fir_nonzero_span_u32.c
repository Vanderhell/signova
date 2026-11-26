#include <signova/signova_fir_nonzero_span_u32.h>

#include <stddef.h>

bool signova_fir_nonzero_span_u32(const int32_t *coefficients, uint32_t count,
                             uint32_t *start, uint32_t *span_length)
{
    uint32_t first, last, i;
    if (coefficients == NULL || count == 0u || start == NULL ||
        span_length == NULL || start == span_length) return false;
    first = count;
    last = 0u;
    for (i = 0u; i < count; ++i) {
        if (coefficients[i] != 0) {
            if (first == count) first = i;
            last = i;
        }
    }
    if (first == count) {
        *start = 0u;
        *span_length = 0u;
    } else {
        *start = first;
        *span_length = last - first + 1u;
    }
    return true;
}
