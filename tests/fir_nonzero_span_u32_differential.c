#include <signova/signova_fir_nonzero_span_u32.h>
#include <stdint.h>

static uint32_t state = UINT32_C(0x3339cafe);
static uint32_t next_u32(void)
{
    state ^= state << 13; state ^= state >> 17; state ^= state << 5;
    return state;
}

int main(void)
{
    int32_t coefficients[129];
    uint32_t run, i, count, start, length, first, last, found;
    for (run = 0; run < 200000u; ++run) {
        count = 1u + next_u32() % 129u;
        first = count; last = 0u; found = 0u;
        for (i = 0; i < count; ++i) {
            coefficients[i] = (next_u32() & 3u) == 0u ? 0 : (int32_t)next_u32();
            if (coefficients[i] != 0) {
                if (found == 0u) first = i;
                last = i; found = 1u;
            }
        }
        if (!signova_fir_nonzero_span_u32(coefficients, count, &start, &length)) return 1;
        if (found == 0u) {
            if (start != 0u || length != 0u) return 2;
        } else if (start != first || length != last - first + 1u) {
            return 3;
        }
    }
    return 0;
}
