#include <signova/signova_dither_round_i32.h>
#include <stddef.h>

bool signova_dither_round_i32(int32_t value, int32_t step,
                         uint32_t random_below_step, int32_t *rounded)
{
    int64_t q, remainder, lower, result;
    if (rounded == NULL || step <= 0 || random_below_step >= (uint32_t)step)
        return false;
    q = (int64_t)value / step;
    remainder = (int64_t)value % step;
    if (remainder < 0) {
        --q;
        remainder += step;
    }
    lower = q * step;
    result = lower + (random_below_step < (uint32_t)remainder ? step : 0);
    if (result < INT32_MIN || result > INT32_MAX) return false;
    *rounded = (int32_t)result;
    return true;
}
