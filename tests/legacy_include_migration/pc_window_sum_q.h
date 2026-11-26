#ifndef RM_WINDOW_SUM_Q_H
#define RM_WINDOW_SUM_Q_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Exact signed sum of nonempty same-scale Q-format window coefficients.
 * Returns the sum in int64 at the same implicit Q scale. At most UINT32_MAX
 * coefficients are accepted. Failure leaves *sum_q unchanged. */
bool pc_window_sum_q(const int32_t *weights_q, size_t count, int64_t *sum_q);

#endif
