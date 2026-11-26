#include <signova/signova_window_gain_coherent_q.h>

#include <limits.h>

bool signova_window_gain_coherent_q(const int32_t *weights_q, size_t count,
                               int32_t *gain_q)
{
    int64_t sum = 0;
    int64_t quotient;
    int64_t remainder;
    uint64_t magnitude;
    uint64_t denominator;
    size_t i;

    if (weights_q == 0 || gain_q == 0 || count == 0u ||
        count > (size_t)UINT32_MAX) {
        return false;
    }

    for (i = 0u; i < count; ++i) {
        sum += weights_q[i];
    }

    denominator = (uint64_t)count;
    quotient = sum / (int64_t)denominator;
    remainder = sum % (int64_t)denominator;
    magnitude = (remainder < 0) ? (uint64_t)(-remainder) : (uint64_t)remainder;

    if (magnitude > denominator - magnitude ||
        (magnitude == denominator - magnitude && (quotient % 2) != 0)) {
        quotient += (sum < 0) ? -1 : 1;
    }

    if (quotient < INT32_MIN || quotient > INT32_MAX) {
        return false;
    }
    *gain_q = (int32_t)quotient;
    return true;
}
