#include <signova/signova_doppler_frequency_q.h>
#include <stddef.h>

bool signova_doppler_frequency_q(int32_t velocity_q16_16_m_s, uint32_t carrier_khz,
                            int32_t *doppler_hz)
{
    int64_t velocity = velocity_q16_16_m_s;
    bool negative;
    uint64_t numerator, denominator, q, r;
    if (doppler_hz == NULL || velocity < -INT64_C(1000000000) ||
        velocity > INT64_C(1000000000) || carrier_khz < 100000u ||
        carrier_khz > 100000000u) return false;
    negative = velocity < 0;
    if (negative) velocity = -velocity;
    numerator = (uint64_t)velocity * (uint64_t)carrier_khz * UINT64_C(125);
    denominator = UINT64_C(299792458) * UINT64_C(4096);
    q = numerator / denominator;
    r = numerator % denominator;
    if (r > denominator - r || (r == denominator - r && (q & 1u) != 0u)) ++q;
    *doppler_hz = negative ? -(int32_t)q : (int32_t)q;
    return true;
}
