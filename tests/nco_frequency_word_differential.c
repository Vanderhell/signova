#include <signova/signova_nco_frequency_word_u32.h>

#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t rng_state = UINT32_C(0x2d945b71);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static uint32_t reference_word(uint32_t frequency, uint32_t sample_rate)
{
    const uint64_t numerator = (uint64_t)frequency * UINT64_C(0x100000000);
    uint64_t q = numerator / sample_rate;
    const uint64_t remainder = numerator % sample_rate;
    if (remainder * 2u > sample_rate ||
        (remainder * 2u == sample_rate && (q & 1u))) ++q;
    return q == UINT64_C(0x100000000) ? 0u : (uint32_t)q;
}

int main(void)
{
    uint32_t out = UINT32_C(0xa5a5a5a5);
    uint32_t iteration;
    CHECK(!signova_nco_frequency_word_u32(1u, 0u, &out) && out == UINT32_C(0xa5a5a5a5));
    CHECK(!signova_nco_frequency_word_u32(8u, 8u, &out) && out == UINT32_C(0xa5a5a5a5));
    CHECK(!signova_nco_frequency_word_u32(9u, 8u, &out) && out == UINT32_C(0xa5a5a5a5));
    CHECK(!signova_nco_frequency_word_u32(0u, 1u, NULL));
    CHECK(signova_nco_frequency_word_u32(0u, UINT32_MAX, &out) && out == 0u);
    CHECK(signova_nco_frequency_word_u32(UINT32_MAX - 1u, UINT32_MAX, &out));
    CHECK(out == reference_word(UINT32_MAX - 1u, UINT32_MAX));
    CHECK(signova_nco_frequency_word_u32(7u, 8u, &out) && out == UINT32_C(0xe0000000));
    CHECK(signova_nco_frequency_word_u32(1u, 2u, &out) && out == UINT32_C(0x80000000));

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint32_t sample_rate = 1u + next_u32() % UINT32_MAX;
        const uint32_t frequency = next_u32() % sample_rate;
        CHECK(signova_nco_frequency_word_u32(frequency, sample_rate, &out));
        CHECK(out == reference_word(frequency, sample_rate));
    }
    return 0;
}
