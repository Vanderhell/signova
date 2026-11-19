#ifndef RM_WINDOW_GAIN_COHERENT_Q_H
#define RM_WINDOW_GAIN_COHERENT_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Return nearest-even average of count signed Q-format window coefficients.
 * The result has the same fractional scale as each input coefficient.
 * count must be in 1..UINT32_MAX. Failure leaves *gain_q unchanged. */
bool pc_window_gain_coherent_q(const int32_t *weights_q, size_t count,
                               int32_t *gain_q);

#endif
