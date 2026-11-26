#ifndef RM_WINDOW_BARTLETT_Q_H
#define RM_WINDOW_BARTLETT_Q_H

#include <stdbool.h>
#include <stdint.h>

/* Return one symmetric Bartlett-window coefficient in signed QF, F=0..30.
 * Length zero and out-of-range indices are invalid. A singleton window is
 * defined as zero; lengths >=2 use 2*min(index,length-1-index)/(length-1).
 * The exact rational coefficient is rounded to nearest, ties to even.
 * On failure, *weight_q is unchanged. */
bool pc_window_bartlett_q(uint32_t index, uint32_t length,
                          uint8_t fractional_bits, int32_t *weight_q);

#endif
