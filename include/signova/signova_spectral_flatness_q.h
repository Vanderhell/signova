#ifndef SIGNOVA_SIGNOVA_SPECTRAL_FLATNESS_Q_H
#define SIGNOVA_SIGNOVA_SPECTRAL_FLATNESS_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_experiment_spectral_flatness_q(const uint32_t *weights, uint32_t count, uint32_t *flatness_q16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SPECTRAL_FLATNESS_Q_H */
