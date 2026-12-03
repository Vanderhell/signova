#include <signova/signova_signal_form_factor_q.h>
#include <signova/signova_signal_impulse_factor_q.h>
#include <signova/signova_signal_clearance_factor_q.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t rng_state = UINT32_C(0x61b2f3a9);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static uint32_t impulse_reference(const int16_t *samples, uint16_t count)
{
    uint64_t sum = 0u;
    uint32_t peak = 0u;
    uint16_t i;
    for (i = 0u; i < count; ++i) {
        const int32_t x = samples[i];
        const uint32_t mag = (uint32_t)(x < 0 ? -x : x);
        if (mag > peak) peak = mag;
        sum += mag;
    }
    return (uint32_t)(((uint64_t)peak * count * UINT64_C(65536)) / sum);
}

static uint32_t form_reference(const int16_t *samples, uint16_t count)
{
    uint64_t sum_abs = 0u, sum_sq = 0u;
    uint16_t i;
    long double scaled;
    for (i = 0u; i < count; ++i) {
        const int32_t x = samples[i];
        const uint32_t mag = (uint32_t)(x < 0 ? -x : x);
        sum_abs += mag;
        sum_sq += (uint64_t)((int64_t)x * x);
    }
    scaled = sqrtl((long double)count * (long double)sum_sq) * 65536.0L / (long double)sum_abs;
    return (uint32_t)floorl(scaled);
}

static uint32_t clearance_reference(const int16_t *samples, uint16_t count)
{
    uint64_t root_sum = 0u;
    uint32_t peak = 0u;
    uint16_t i;
    uint64_t mean_root;
    uint64_t denominator;
    for (i = 0u; i < count; ++i) {
        const int32_t x = samples[i];
        const uint32_t mag = (uint32_t)(x < 0 ? -x : x);
        const uint64_t root = (uint64_t)floorl(sqrtl((long double)mag) * 65536.0L);
        if (mag > peak) peak = mag;
        root_sum += root;
    }
    mean_root = root_sum / count;
    denominator = mean_root * mean_root;
    return (uint32_t)(((uint64_t)peak << 48) / denominator);
}

int main(void)
{
    int16_t samples[256];
    uint32_t form_out = 0u, impulse_out = 0u;
    uint32_t iteration;
    const int16_t zeros[3] = { 0, 0, 0 };

    CHECK(!signova_signal_form_factor_q(NULL, 1u, &form_out));
    CHECK(form_out == 0u);
    CHECK(!signova_signal_impulse_factor_q(NULL, 1u, &impulse_out));
    CHECK(impulse_out == 0u);
    CHECK(!signova_signal_form_factor_q(zeros, 3u, &form_out));
    CHECK(form_out == 0u);
    CHECK(!signova_signal_impulse_factor_q(zeros, 3u, &impulse_out));
    CHECK(impulse_out == 0u);
    CHECK(!signova_signal_clearance_factor_q(NULL, 1u, &form_out));
    CHECK(form_out == 0u);
    CHECK(!signova_signal_clearance_factor_q(zeros, 3u, &form_out));
    CHECK(form_out == 0u);
    CHECK(!signova_signal_form_factor_q(samples, 0u, &form_out));
    CHECK(!signova_signal_form_factor_q(samples, 257u, &form_out));
    CHECK(!signova_signal_impulse_factor_q(samples, 0u, &impulse_out));
    CHECK(!signova_signal_impulse_factor_q(samples, 257u, &impulse_out));
    CHECK(!signova_signal_clearance_factor_q(samples, 0u, &form_out));
    CHECK(!signova_signal_clearance_factor_q(samples, 65u, &form_out));

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint16_t count = (uint16_t)(1u + next_u32() % 256u);
        uint16_t i;
        uint64_t sum_abs = 0u;
        for (i = 0u; i < count; ++i) {
            samples[i] = (int16_t)(uint16_t)next_u32();
            if (samples[i] < 0) sum_abs += (uint32_t)(-(int32_t)samples[i]);
            else sum_abs += (uint32_t)samples[i];
        }
        if (sum_abs == 0u) samples[0] = 1;

        CHECK(signova_signal_impulse_factor_q(samples, count, &impulse_out));
        CHECK(impulse_out == impulse_reference(samples, count));
        CHECK(signova_signal_form_factor_q(samples, count, &form_out));
        {
            const uint32_t ref = form_reference(samples, count);
            const uint32_t delta = form_out > ref ? form_out - ref : ref - form_out;
            CHECK(delta <= 1u);
        }
    }

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint16_t count = (uint16_t)(1u + next_u32() % 64u);
        uint16_t i;
        uint64_t sum_abs = 0u;
        for (i = 0u; i < count; ++i) {
            samples[i] = (int16_t)(uint16_t)next_u32();
            sum_abs += samples[i] < 0 ? (uint32_t)(-(int32_t)samples[i]) : (uint32_t)samples[i];
        }
        if (sum_abs == 0u) samples[0] = 1;
        CHECK(signova_signal_clearance_factor_q(samples, count, &form_out));
        CHECK(form_out == clearance_reference(samples, count));
    }

    {
        const int16_t extreme[2] = { INT16_MIN, INT16_MAX };
        CHECK(signova_signal_impulse_factor_q(extreme, 2u, &impulse_out));
        CHECK(impulse_out == impulse_reference(extreme, 2u));
        CHECK(signova_signal_form_factor_q(extreme, 2u, &form_out));
        {
            const uint32_t ref = form_reference(extreme, 2u);
            const uint32_t delta = form_out > ref ? form_out - ref : ref - form_out;
            CHECK(delta <= 1u);
        }
        CHECK(signova_signal_clearance_factor_q(extreme, 2u, &form_out));
        CHECK(form_out == clearance_reference(extreme, 2u));
    }
    return 0;
}
