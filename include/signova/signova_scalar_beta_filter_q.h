#ifndef SIGNOVA_SIGNOVA_SCALAR_BETA_FILTER_Q_H
#define SIGNOVA_SIGNOVA_SCALAR_BETA_FILTER_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Alpha-beta tracker velocity correction, all Q16.16.
 * beta is in [0,1], interval is positive. On failure output is unchanged. */
bool signova_scalar_beta_filter_q(int32_t predicted_velocity_q16_16,
                             int32_t predicted_position_q16_16,
                             int32_t measured_position_q16_16,
                             uint32_t beta_q16_16,
                             uint32_t interval_q16_16,
                             int32_t *updated_velocity_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SCALAR_BETA_FILTER_Q_H */
