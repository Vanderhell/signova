#include <signova/signova_signal_clip_count_u32.h>
#include <signova/signova_signal_saturation_ratio_q.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t rng_state = UINT32_C(0xb1937d25);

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

static uint32_t count_reference(const int32_t *samples, uint32_t count)
{
    uint32_t clipped = 0u, i;
    for (i = 0u; i < count; ++i)
        if (samples[i] == INT32_MIN || samples[i] == INT32_MAX) ++clipped;
    return clipped;
}

static uint32_t ratio_reference(uint32_t clipped, uint32_t count)
{
    const uint64_t scaled = (uint64_t)clipped * UINT64_C(65536);
    uint64_t q = scaled / count;
    const uint64_t r = scaled % count;
    if (2u * r > count || (2u * r == count && (q & 1u))) ++q;
    return (uint32_t)q;
}

int main(void)
{
    int32_t samples[512];
    uint32_t count_out = 77u, ratio_out = 88u;
    uint32_t iteration;
    CHECK(signova_signal_clip_count_u32(NULL, 0u, &count_out) && count_out == 0u);
    CHECK(!signova_signal_clip_count_u32(NULL, 1u, &count_out) && count_out == 0u);
    CHECK(!signova_signal_clip_count_u32(samples, 1u, NULL));
    CHECK(!signova_signal_saturation_ratio_q(NULL, 1u, &ratio_out) && ratio_out == 88u);
    CHECK(!signova_signal_saturation_ratio_q(samples, 0u, &ratio_out) && ratio_out == 88u);
    CHECK(!signova_signal_saturation_ratio_q(samples, 1u, NULL));

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint32_t n = 1u + next_u32() % 512u;
        uint32_t i;
        for (i = 0u; i < n; ++i) {
            const uint32_t kind = next_u32() & 15u;
            if (kind == 0u) samples[i] = INT32_MIN;
            else if (kind == 1u) samples[i] = INT32_MAX;
            else samples[i] = next_i32();
        }
        {
            const uint32_t clipped = count_reference(samples, n);
            CHECK(signova_signal_clip_count_u32(samples, n, &count_out));
            CHECK(count_out == clipped);
            CHECK(signova_signal_saturation_ratio_q(samples, n, &ratio_out));
            CHECK(ratio_out == ratio_reference(clipped, n));
        }
    }
    {
        const int32_t full[4] = { INT32_MIN, INT32_MAX, INT32_MIN, INT32_MAX };
        CHECK(signova_signal_saturation_ratio_q(full, 4u, &ratio_out));
        CHECK(ratio_out == 65536u);
        CHECK(signova_signal_clip_count_u32(full, 4u, &count_out));
        CHECK(count_out == 4u);
    }
    return 0;
}
