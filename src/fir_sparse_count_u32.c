#include <signova/signova_fir_sparse_count_u32.h>

#include <stddef.h>

bool signova_fir_sparse_count_u32(const int32_t *coefficients, uint32_t count,
                             uint32_t *nonzero_count)
{
    uint32_t total = 0u;
    uint32_t i;
    if (coefficients == NULL || count == 0u || nonzero_count == NULL) return false;
    for (i = 0u; i < count; ++i)
        if (coefficients[i] != 0) ++total;
    *nonzero_count = total;
    return true;
}
