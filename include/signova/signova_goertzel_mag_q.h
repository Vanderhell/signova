#ifndef SIGNOVA_SIGNOVA_GOERTZEL_MAG_Q_H
#define SIGNOVA_SIGNOVA_GOERTZEL_MAG_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_experiment_goertzel_mag_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *magnitude_q15);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_GOERTZEL_MAG_Q_H */
