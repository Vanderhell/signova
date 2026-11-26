#ifndef SIGNOVA_SIGNOVA_TWIDDLE_Q_H
#define SIGNOVA_SIGNOVA_TWIDDLE_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_experiment_twiddle_q(uint32_t phase_q0_32, int32_t *cos_q15, int32_t *sin_q15);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_TWIDDLE_Q_H */
