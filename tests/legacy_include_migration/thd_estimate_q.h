#ifndef RM_EXPERIMENT_THD_ESTIMATE_Q_H
#define RM_EXPERIMENT_THD_ESTIMATE_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_thd_estimate_q(const uint16_t *powers, uint32_t count, uint32_t *thd_q16);
#endif
