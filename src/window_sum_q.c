#include <stddef.h>
#include <signova/signova_window_sum_q.h>

bool signova_window_sum_q(const int32_t *weights_q, size_t count, int64_t *sum_q)
{
    size_t i;
    int64_t total = 0;

    if (weights_q == NULL || sum_q == NULL || count == 0u) return false;
#if SIZE_MAX > UINT32_MAX
    if (count > (size_t)UINT32_MAX) return false;
#endif
    /* For n<=UINT32_MAX, every int32 prefix sum is inside int64. */
    for (i = 0u; i < count; ++i) total += (int64_t)weights_q[i];
    *sum_q = total;
    return true;
}
