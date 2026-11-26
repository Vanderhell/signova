#ifndef RM_EXPERIMENT_GOERTZEL_POWER_Q_H
#define RM_EXPERIMENT_GOERTZEL_POWER_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_goertzel_power_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint64_t *power_q30);
#endif
