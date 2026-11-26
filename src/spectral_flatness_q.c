#include <signova/signova_spectral_flatness_q.h>
#include <stddef.h>

#define Q30 UINT64_C(1073741824)

static int64_t log2_q30(uint64_t x)
{
    uint64_t original = x, m, z, z2, power, sum, frac;
    uint32_t e = 0u;
    unsigned k;
    while (x >= 2u) { x >>= 1; ++e; }
    m = e <= 30u ? original << (30u - e) : original >> (e - 30u);
    z = ((m - Q30) << 30) / (m + Q30);
    z2 = (z * z) >> 30;
    power = z;
    sum = z;
    for (k = 1u; k < 8u; ++k) {
        power = (power * z2) >> 30;
        sum += power / (uint64_t)(2u * k + 1u);
    }
    frac = (sum * UINT64_C(3098164009) + (Q30 >> 1)) >> 30;
    return (int64_t)((uint64_t)e * Q30 + frac);
}

static uint32_t exp2_q16(int64_t x)
{
    int64_t whole = x / (int64_t)Q30;
    uint64_t frac, u, term = Q30, sum = Q30, scaled, remainder, half;
    unsigned n;
    if (x < 0 && x % (int64_t)Q30 != 0) --whole;
    if (whole > 0) return 65536u;
    if (whole <= -50) return 0u;
    frac = (uint64_t)(x - whole * (int64_t)Q30);
    u = (frac * UINT64_C(744261118)) >> 30;
    for (n = 1u; n <= 16u; ++n) {
        term = (term * u) >> 30;
        term /= n;
        sum += term;
    }
    {
        unsigned shift = (unsigned)(14 - whole);
        if (shift >= 64u) return 0u;
        scaled = sum >> shift;
        remainder = sum & ((UINT64_C(1) << shift) - 1u);
        half = UINT64_C(1) << (shift - 1u);
        if (remainder > half || (remainder == half && (scaled & 1u) != 0u)) ++scaled;
    }
    return scaled > 65536u ? 65536u : (uint32_t)scaled;
}

bool signova_experiment_spectral_flatness_q(const uint32_t *weights, uint32_t count, uint32_t *flatness_q16)
{
    uint64_t total = 0u;
    int64_t sum_log = 0, flat_log;
    uint32_t i, minv = UINT32_MAX, maxv = 0u, has_zero = 0u;
    if (weights == NULL || flatness_q16 == NULL || count == 0u || count > 64u) return false;
    for (i = 0u; i < count; ++i) {
        if (weights[i] == 0u) { has_zero = 1u; continue; }
        total += weights[i];
        sum_log += log2_q30(weights[i]);
        if (weights[i] < minv) minv = weights[i];
        if (weights[i] > maxv) maxv = weights[i];
    }
    if (total == 0u) return false;
    if (has_zero != 0u) { *flatness_q16 = 0u; return true; }
    if (minv == maxv) { *flatness_q16 = 65536u; return true; }
    flat_log = sum_log / (int64_t)count - log2_q30(total) + log2_q30(count);
    if (flat_log > 0) flat_log = 0;
    *flatness_q16 = exp2_q16(flat_log);
    return true;
}
