#ifndef SIGNOVA_INTERNAL_FIR_GAIN_DC_Q_H
#define SIGNOVA_INTERNAL_FIR_GAIN_DC_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Return the exact DC gain numerator, sum(coefficients), in signed int64.
 * Input coefficients share an implicit Q scale; the output keeps that scale.
 * Null/empty input fails without modifying *gain_q. */
static inline bool signova_internal_fir_gain_dc_q(const int32_t *coefficients, uint32_t count,
                                                   int64_t *gain_q)
{
    int64_t sum = 0;
    uint32_t i;
    if (coefficients == NULL || count == 0u || gain_q == NULL) return false;
    for (i = 0u; i < count; ++i) sum += coefficients[i];
    *gain_q = sum;
    return true;
}

#endif
