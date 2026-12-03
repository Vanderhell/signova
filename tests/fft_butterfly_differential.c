#include <signova/signova_fft_butterfly_q.h>

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t rng_state = UINT32_C(0xb4e19735);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int16_t next_i16(void)
{
    const uint16_t bits = (uint16_t)next_u32();
    if (bits <= (uint16_t)INT16_MAX) return (int16_t)bits;
    return (int16_t)(-(int32_t)(UINT16_MAX - bits + 1u));
}

static int32_t round_reference(int64_t value)
{
    const uint64_t magnitude = (uint64_t)(value < 0 ? -value : value);
    uint64_t q = magnitude / UINT64_C(32768);
    const uint64_t r = magnitude % UINT64_C(32768);
    if (r * 2u > UINT64_C(32768) || (r * 2u == UINT64_C(32768) && (q & 1u))) ++q;
    return value < 0 ? -(int32_t)q : (int32_t)q;
}

static int32_t clamp_twiddle(int32_t value)
{
    if (value < -32768) return -32768;
    if (value > 32768) return 32768;
    return value;
}

int main(void)
{
    signova_complex_q15 a, b;
    signova_twiddle_q15 w;
    signova_complex_wide_q15 out_a, out_b, expected_a, expected_b;
    uint32_t iteration;
    out_a.real_q15 = 91; out_a.imag_q15 = 92;
    out_b.real_q15 = 93; out_b.imag_q15 = 94;
    a.real_q15 = 1; a.imag_q15 = 0; b.real_q15 = 1; b.imag_q15 = 0;
    w.real_q15 = 16384; w.imag_q15 = 0;
    CHECK(signova_fft_butterfly_q(&a, &b, &w, &out_a, &out_b));
    CHECK(out_a.real_q15 == 1 && out_b.real_q15 == 1);
    w.real_q15 = 32769;
    CHECK(!signova_fft_butterfly_q(&a, &b, &w, &out_a, &out_b));
    CHECK(out_a.real_q15 == 1 && out_b.real_q15 == 1);
    w.real_q15 = 32768;
    CHECK(!signova_fft_butterfly_q(NULL, &b, &w, &out_a, &out_b));
    CHECK(!signova_fft_butterfly_q(&a, &b, &w, &out_a, &out_a));

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        int64_t product_re, product_im;
        a.real_q15 = next_i16(); a.imag_q15 = next_i16();
        b.real_q15 = next_i16(); b.imag_q15 = next_i16();
        w.real_q15 = clamp_twiddle((int32_t)(next_u32() % 65538u) - 32769);
        w.imag_q15 = clamp_twiddle((int32_t)(next_u32() % 65538u) - 32769);
        product_re = (int64_t)b.real_q15 * w.real_q15 - (int64_t)b.imag_q15 * w.imag_q15;
        product_im = (int64_t)b.real_q15 * w.imag_q15 + (int64_t)b.imag_q15 * w.real_q15;
        expected_a.real_q15 = (int32_t)a.real_q15 + round_reference(product_re);
        expected_a.imag_q15 = (int32_t)a.imag_q15 + round_reference(product_im);
        expected_b.real_q15 = (int32_t)a.real_q15 - round_reference(product_re);
        expected_b.imag_q15 = (int32_t)a.imag_q15 - round_reference(product_im);
        CHECK(signova_fft_butterfly_q(&a, &b, &w, &out_a, &out_b));
        CHECK(out_a.real_q15 == expected_a.real_q15 && out_a.imag_q15 == expected_a.imag_q15);
        CHECK(out_b.real_q15 == expected_b.real_q15 && out_b.imag_q15 == expected_b.imag_q15);
    }
    return 0;
}
