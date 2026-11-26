#ifndef RM_EXPERIMENT_SPECTRAL_CENTROID_Q_H
#define RM_EXPERIMENT_SPECTRAL_CENTROID_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_spectral_centroid_q(const uint32_t *weights,uint32_t count,uint32_t *centroid_bin_q16);
#endif
