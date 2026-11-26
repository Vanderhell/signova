#ifndef RM_EXPERIMENT_SPECTRAL_FLATNESS_Q_H
#define RM_EXPERIMENT_SPECTRAL_FLATNESS_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_spectral_flatness_q(const uint32_t *weights, uint32_t count, uint32_t *flatness_q16);
#endif
