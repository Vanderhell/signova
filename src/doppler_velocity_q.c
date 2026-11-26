#include <signova/signova_doppler_velocity_q.h>
#include <stddef.h>

bool signova_doppler_velocity_q(int32_t doppler_hz, uint32_t carrier_khz,
                           int64_t *velocity_q16_16_m_s)
{
    const int64_t c_m_s = INT64_C(299792458);
    int64_t shift;
    uint64_t numerator, denominator, q, r;
    bool negative;
    if (velocity_q16_16_m_s == NULL || doppler_hz < -100000 || doppler_hz > 100000 || carrier_khz < 100000u) return false;
    shift = (int64_t)doppler_hz;
    negative = shift < 0;
    if (negative) shift = -shift;
    numerator = (uint64_t)shift * (uint64_t)c_m_s * UINT64_C(65536);
    denominator = (uint64_t)carrier_khz * UINT64_C(2000);
    q = numerator / denominator;
    r = numerator % denominator;
    if (r > denominator - r || (r == denominator - r && (q & 1u) != 0u)) ++q;
    *velocity_q16_16_m_s = negative ? -(int64_t)q : (int64_t)q;
    return true;
}
