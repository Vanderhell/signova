#include <signova/signova_thd_estimate_q.h>
#include <stddef.h>

static uint64_t isqrt_u64(uint64_t value)
{
    uint64_t remainder = value, root = 0u, bit = UINT64_C(1) << 62;
    while (bit > remainder) bit >>= 2;
    while (bit != 0u) {
        if (remainder >= root + bit) {
            remainder -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    return root;
}

bool signova_experiment_thd_estimate_q(const uint16_t *powers, uint32_t count, uint32_t *thd_q16)
{
    uint64_t harmonic_sum = 0u, scaled, root, midpoint, lhs, rhs;
    uint32_t i;
    if (powers == NULL || thd_q16 == NULL || count == 0u || count > 16u || powers[0] == 0u) return false;
    for (i = 1u; i < count; ++i) harmonic_sum += powers[i];
    scaled = (harmonic_sum << 32) / powers[0];
    root = isqrt_u64(scaled);
    midpoint = root * 2u + 1u;
    lhs = harmonic_sum << 34;
    rhs = (uint64_t)powers[0] * midpoint * midpoint;
    if (lhs > rhs || (lhs == rhs && (root & 1u) != 0u)) ++root;
    *thd_q16 = (uint32_t)root;
    return true;
}
