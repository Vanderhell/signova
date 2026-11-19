#include "../include/pc_fir_normalize_dc_q.h"
#include <stdint.h>
#include <stddef.h>

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *state = x;
    return x;
}

static int32_t as_i32(uint32_t bits)
{
    if (bits <= INT32_MAX) return (int32_t)bits;
    return (int32_t)(-1 - (int64_t)(UINT32_MAX - bits));
}

static __int128 round_ratio(__int128 numerator, __int128 denominator)
{
    const int negative = (numerator < 0) != (denominator < 0);
    const unsigned __int128 n = numerator < 0 ?
        (unsigned __int128)(-(numerator + 1)) + 1u : (unsigned __int128)numerator;
    const unsigned __int128 d = denominator < 0 ?
        (unsigned __int128)(-(denominator + 1)) + 1u : (unsigned __int128)denominator;
    unsigned __int128 q = n / d, r = n % d;
    if (2u*r > d || (2u*r == d && (q & 1u) != 0u)) ++q;
    return negative ? -(__int128)q : (__int128)q;
}

int main(void)
{
    int32_t input[16], actual[16];
    uint32_t seed = UINT32_C(0x3325DCA5), run;
    for (run = 0u; run < 200000u; ++run) {
        const uint32_t count = 1u + next_u32(&seed) % 16u;
        const uint32_t f = next_u32(&seed) % 32u;
        __int128 total = 0;
        int expected_ok = 1;
        uint32_t i;
        for (i = 0u; i < count; ++i) {
            input[i] = as_i32(next_u32(&seed));
            total += input[i];
            actual[i] = INT32_C(0x12345678);
        }
        if (total == 0) expected_ok = 0;
        if (expected_ok) {
            const __int128 scale = (__int128)1 << f;
            for (i = 0u; i < count; ++i) {
                const __int128 value = round_ratio((__int128)input[i]*scale, total);
                if (value < INT32_MIN || value > INT32_MAX) expected_ok = 0;
            }
        }
        {
            const int actual_ok = pc_fir_normalize_dc_q(input, count, f, actual);
            if (actual_ok != expected_ok) return 1;
            if (actual_ok) {
                const __int128 scale = (__int128)1 << f;
                for (i = 0u; i < count; ++i) {
                    const __int128 expected = round_ratio((__int128)input[i]*scale, total);
                    if (actual[i] != (int32_t)expected) return 2;
                }
            } else {
                for (i = 0u; i < count; ++i)
                    if (actual[i] != INT32_C(0x12345678)) return 3;
            }
        }
    }
    return 0;
}
