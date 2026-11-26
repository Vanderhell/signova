#ifndef SIGNOVA_SIGNOVA_GOERTZEL_POWER_Q_H
#define SIGNOVA_SIGNOVA_GOERTZEL_POWER_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_experiment_goertzel_power_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint64_t *power_q30);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_GOERTZEL_POWER_Q_H */
