#ifndef RM_SCALAR_BETA_FILTER_Q_H
#define RM_SCALAR_BETA_FILTER_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Alpha-beta tracker velocity correction, all Q16.16.
 * beta is in [0,1], interval is positive. On failure output is unchanged. */
bool pc_scalar_beta_filter_q(int32_t predicted_velocity_q16_16,
                             int32_t predicted_position_q16_16,
                             int32_t measured_position_q16_16,
                             uint32_t beta_q16_16,
                             uint32_t interval_q16_16,
                             int32_t *updated_velocity_q16_16);
#endif
