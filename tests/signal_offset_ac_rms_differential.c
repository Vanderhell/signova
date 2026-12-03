#include <signova/signova_signal_dc_offset_i32.h>
#include <signova/signova_signal_ac_rms_i32.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t rng_state = UINT32_C(0x951ec3d7);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int32_t next_i32(void)
{
    const uint32_t value = next_u32();
    if (value <= (uint32_t)INT32_MAX) return (int32_t)value;
    return (int32_t)(-(int64_t)(UINT32_MAX - value + 1u));
}

static int32_t dc_reference(const int32_t *samples, uint32_t count)
{
    int64_t sum = 0;
    uint32_t i;
    uint64_t magnitude;
    uint64_t rounded;
    int negative;
    for (i = 0u; i < count; ++i) sum += samples[i];
    negative = sum < 0;
    magnitude = (uint64_t)(negative ? -sum : sum);
    rounded = magnitude / count;
    {
        const uint64_t rem = magnitude % count;
        if (2u * rem > count || (2u * rem == count && (rounded & 1u))) ++rounded;
    }
    return negative ? -(int32_t)rounded : (int32_t)rounded;
}

static uint32_t ac_rms_reference(const int16_t *samples, uint16_t count)
{
    int64_t sum = 0;
    uint64_t sum_sq = 0u;
    uint64_t d, n2, q;
    uint16_t i;
    for (i = 0u; i < count; ++i) {
        const int64_t x = samples[i];
        sum += x;
        sum_sq += (uint64_t)(x * x);
    }
    d = (uint64_t)count * sum_sq - (uint64_t)(sum * sum);
    n2 = (uint64_t)count * count;
    q = (uint64_t)floorl(sqrtl((long double)d) / count);
    {
        const uint64_t lhs = 4u * d;
        const uint64_t mid = 2u * q + 1u;
        const uint64_t rhs = mid * mid * n2;
        if (lhs > rhs || (lhs == rhs && (q & 1u))) ++q;
    }
    return (uint32_t)q;
}

int main(void)
{
    int32_t wide[256];
    int16_t narrow[256];
    int32_t dc = 123;
    uint32_t rms = 456u;
    uint32_t iteration;
    const int32_t dc_ties[][2] = { { -1, 0 }, { -1, -2 }, { 1, 2 }, { 2, 3 } };
    uint32_t i;

    CHECK(!signova_signal_dc_offset_i32(NULL, 1u, &dc) && dc == 123);
    CHECK(!signova_signal_dc_offset_i32(wide, 0u, &dc) && dc == 123);
    CHECK(!signova_signal_dc_offset_i32(wide, 1u, NULL));
    for (i = 0u; i < 4u; ++i) {
        CHECK(signova_signal_dc_offset_i32(dc_ties[i], 2u, &dc));
        CHECK(dc == dc_reference(dc_ties[i], 2u));
    }
    CHECK(!signova_signal_ac_rms_i32(NULL, 1u, &rms) && rms == 456u);
    CHECK(!signova_signal_ac_rms_i32(narrow, 0u, &rms) && rms == 456u);
    CHECK(!signova_signal_ac_rms_i32(narrow, 257u, &rms) && rms == 456u);
    CHECK(!signova_signal_ac_rms_i32(narrow, 1u, NULL));

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint32_t n32 = 1u + next_u32() % 256u;
        const uint16_t n16 = (uint16_t)n32;
        for (i = 0u; i < n32; ++i) {
            wide[i] = next_i32();
            narrow[i] = (int16_t)(uint16_t)next_u32();
        }
        CHECK(signova_signal_dc_offset_i32(wide, n32, &dc));
        CHECK(dc == dc_reference(wide, n32));
        CHECK(signova_signal_ac_rms_i32(narrow, n16, &rms));
        CHECK(rms == ac_rms_reference(narrow, n16));
    }
    {
        const int16_t extremes[2] = { INT16_MIN, INT16_MAX };
        CHECK(signova_signal_ac_rms_i32(extremes, 2u, &rms));
        CHECK(rms == ac_rms_reference(extremes, 2u));
    }
    return 0;
}
