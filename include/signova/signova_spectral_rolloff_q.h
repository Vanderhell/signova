#ifndef SIGNOVA_SIGNOVA_SPECTRAL_ROLLOFF_Q_H
#define SIGNOVA_SIGNOVA_SPECTRAL_ROLLOFF_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_experiment_spectral_rolloff_q(const uint32_t *weights, uint32_t count, uint32_t threshold_q16, uint32_t *rolloff_bin);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SPECTRAL_ROLLOFF_Q_H */
