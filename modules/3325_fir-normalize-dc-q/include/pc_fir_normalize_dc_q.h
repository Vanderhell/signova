#ifndef RM_FIR_NORMALIZE_DC_Q_H
#define RM_FIR_NORMALIZE_DC_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Scale same-Q FIR taps to unity DC using per-tap nearest-even rounding.
 * Exact input/output alias is allowed; partial overlap is not. Any invalid
 * input or int32 output overflow fails without modifying the output array. */
bool pc_fir_normalize_dc_q(const int32_t *coefficients, uint32_t count,
                           uint32_t fractional_bits, int32_t *normalized);

#endif
