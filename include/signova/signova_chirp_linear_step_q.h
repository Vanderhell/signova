#ifndef SIGNOVA_SIGNOVA_CHIRP_LINEAR_STEP_Q_H
#define SIGNOVA_SIGNOVA_CHIRP_LINEAR_STEP_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Advance phase by the old Q0.32 tuning word, then add signed slope to it.
 * Both words wrap modulo 2^32. State pointers must be distinct/non-overlap.
 */
bool signova_experiment_chirp_linear_step_q(uint32_t *phase_q0_32,
                                       uint32_t *tuning_word_q0_32,
                                       int32_t slope_word_per_sample);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_CHIRP_LINEAR_STEP_Q_H */
