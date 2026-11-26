#include <signova/signova_radar_peak_interp_q.h>
#include <stddef.h>

bool signova_radar_peak_interp_q(uint32_t left, uint32_t center, uint32_t right,
                            int32_t *delta_q16_16)
{
    int64_t diff, signed_num;
    uint64_t magnitude, denominator, q, r;
    bool negative;
    if (delta_q16_16 == NULL || center < left || center < right) return false;
    denominator = (uint64_t)left + (uint64_t)center + (uint64_t)right;
    if (denominator == 0u) return false;
    diff = (int64_t)right - (int64_t)left;
    signed_num = diff * INT64_C(114688); /* 7/4 * 2^16 */
    negative = signed_num < 0;
    magnitude = negative ? (uint64_t)(-signed_num) : (uint64_t)signed_num;
    q = magnitude / denominator;
    r = magnitude % denominator;
    if (r > denominator - r || (r == denominator - r && (q & 1u) != 0u)) ++q;
    *delta_q16_16 = negative ? -(int32_t)q : (int32_t)q;
    return true;
}
