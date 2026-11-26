#include <signova/signova_fir_sparse_count_u32.h>
#include <stdint.h>

static uint32_t state = UINT32_C(0x3338cafe);
static uint32_t next_u32(void)
{
    state ^= state << 13; state ^= state >> 17; state ^= state << 5;
    return state;
}

int main(void)
{
    int32_t coefficients[129];
    uint32_t run, i, count, actual, expected;
    for (run = 0; run < 200000u; ++run) {
        count = 1u + next_u32() % 129u;
        expected = 0u;
        for (i = 0; i < count; ++i) {
            coefficients[i] = (int32_t)next_u32();
            if (coefficients[i] != 0) ++expected;
        }
        if (!signova_fir_sparse_count_u32(coefficients, count, &actual) ||
            actual != expected) return 1;
    }
    return 0;
}
