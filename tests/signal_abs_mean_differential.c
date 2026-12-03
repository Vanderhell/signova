#include <signova/signova_signal_abs_mean_i32.h>

#include <stdint.h>
#include <stddef.h>
#include <limits.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *state = x;
    return x;
}

static int32_t as_i32(uint32_t bits)
{
    return bits <= INT32_MAX ? (int32_t)bits :
        (int32_t)(-1 - (int64_t)(UINT32_MAX - bits));
}

static uint32_t reference_mean_abs(const int32_t *values, uint32_t count)
{
    uint64_t sum = 0u, q, rem;
    uint32_t i;
    for (i = 0u; i < count; ++i) {
        int64_t value = values[i];
        sum += (uint64_t)(value < 0 ? -value : value);
    }
    q = sum / count;
    rem = sum % count;
    if (rem * 2u > count || (rem * 2u == count && (q & 1u) != 0u)) ++q;
    return (uint32_t)q;
}

int main(void)
{
    int32_t values[16];
    uint32_t output = UINT32_C(0x12345678), seed = UINT32_C(0x0445a91f);
    unsigned i, j;
    values[0] = INT32_MIN;
    CHECK(signova_signal_abs_mean_i32(values, 1u, &output));
    CHECK(output == UINT32_C(2147483648));
    values[0] = INT32_MAX;
    CHECK(signova_signal_abs_mean_i32(values, 1u, &output));
    CHECK(output == (uint32_t)INT32_MAX);
    values[0] = 0; values[1] = 1;
    CHECK(signova_signal_abs_mean_i32(values, 2u, &output) && output == 0u);
    values[0] = 1; values[1] = 2;
    CHECK(signova_signal_abs_mean_i32(values, 2u, &output) && output == 2u);

    output = UINT32_C(0x12345678);
    CHECK(!signova_signal_abs_mean_i32(values, 0u, &output) && output == UINT32_C(0x12345678));
    CHECK(!signova_signal_abs_mean_i32(0, 2u, &output) && output == UINT32_C(0x12345678));
    CHECK(!signova_signal_abs_mean_i32(values, 2u, 0));

    for (i = 0u; i < 100000u; ++i) {
        uint32_t count = (next_u32(&seed) % 16u) + 1u;
        for (j = 0u; j < count; ++j) values[j] = as_i32(next_u32(&seed));
        CHECK(signova_signal_abs_mean_i32(values, count, &output));
        CHECK(output == reference_mean_abs(values, count));
    }
    return 0;
}
