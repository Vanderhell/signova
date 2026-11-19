#ifndef RM_EXPERIMENT_GOERTZEL_MAG_Q_H
#define RM_EXPERIMENT_GOERTZEL_MAG_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_goertzel_mag_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *magnitude_q15);
#endif
