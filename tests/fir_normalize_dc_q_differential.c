#include <signova/signova_fir_normalize_dc_q.h>
#include <stdint.h>
#include <stddef.h>

#if defined(__SIZEOF_INT128__)
__extension__ typedef __int128 signed_wide;
__extension__ typedef unsigned __int128 unsigned_wide;
#else
#error "This optional exact differential oracle requires compiler 128-bit integers"
#endif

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

static signed_wide round_ratio(signed_wide numerator, signed_wide denominator)
{
    const int negative = (numerator < 0) != (denominator < 0);
    const unsigned_wide n = numerator < 0 ?
        (unsigned_wide)(-(numerator + 1)) + 1u : (unsigned_wide)numerator;
    const unsigned_wide d = denominator < 0 ?
        (unsigned_wide)(-(denominator + 1)) + 1u : (unsigned_wide)denominator;
    unsigned_wide q = n / d, r = n % d;
    if (2u*r > d || (2u*r == d && (q & 1u) != 0u)) ++q;
    return negative ? -(signed_wide)q : (signed_wide)q;
}

int main(void)
{
    int32_t input[16], actual[16];
    uint32_t seed = UINT32_C(0x3325DCA5), run;
    for (run = 0u; run < 200000u; ++run) {
        const uint32_t count = 1u + next_u32(&seed) % 16u;
        const uint32_t f = next_u32(&seed) % 32u;
        signed_wide total = 0;
        int expected_ok = 1;
        uint32_t i;
        for (i = 0u; i < count; ++i) {
            input[i] = as_i32(next_u32(&seed));
            total += input[i];
            actual[i] = INT32_C(0x12345678);
        }
        if (total == 0) expected_ok = 0;
        if (expected_ok) {
            const signed_wide scale = (signed_wide)1 << f;
            for (i = 0u; i < count; ++i) {
                const signed_wide value = round_ratio((signed_wide)input[i]*scale, total);
                if (value < INT32_MIN || value > INT32_MAX) expected_ok = 0;
            }
        }
        {
            const int actual_ok = signova_fir_normalize_dc_q(input, count, f, actual);
            if (actual_ok != expected_ok) return 1;
            if (actual_ok) {
                const signed_wide scale = (signed_wide)1 << f;
                for (i = 0u; i < count; ++i) {
                    const signed_wide expected = round_ratio((signed_wide)input[i]*scale, total);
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
