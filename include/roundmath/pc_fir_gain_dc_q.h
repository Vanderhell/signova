#ifndef RM_FIR_GAIN_DC_Q_H
#define RM_FIR_GAIN_DC_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Return the exact DC gain numerator, sum(coefficients), in signed int64.
 * Input coefficients share an implicit Q scale; the output keeps that scale.
 * Null/empty input fails without modifying *gain_q. */
bool pc_fir_gain_dc_q(const int32_t *coefficients, uint32_t count,
                      int64_t *gain_q);

#endif
