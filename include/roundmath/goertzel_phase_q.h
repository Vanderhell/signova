#ifndef RM_EXPERIMENT_GOERTZEL_PHASE_Q_H
#define RM_EXPERIMENT_GOERTZEL_PHASE_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_goertzel_phase_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *phase_q0_32);
#endif
