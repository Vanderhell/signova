#ifndef RM_EXPERIMENT_TWIDDLE_Q_H
#define RM_EXPERIMENT_TWIDDLE_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_twiddle_q(uint32_t phase_q0_32, int32_t *cos_q15, int32_t *sin_q15);
#endif
