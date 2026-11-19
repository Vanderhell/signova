#ifndef RM_EXPERIMENT_SPECTRAL_ROLLOFF_Q_H
#define RM_EXPERIMENT_SPECTRAL_ROLLOFF_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_spectral_rolloff_q(const uint32_t *weights, uint32_t count, uint32_t threshold_q16, uint32_t *rolloff_bin);
#endif
