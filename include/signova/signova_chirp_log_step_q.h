#ifndef SIGNOVA_SIGNOVA_CHIRP_LOG_STEP_Q_H
#define SIGNOVA_SIGNOVA_CHIRP_LOG_STEP_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Advance phase by the old tuning word; scale tuning by a Q1.31 ratio.
 * Rounded nearest-even. On output-range overflow neither state changes.
 */
bool signova_experiment_chirp_log_step_q(uint32_t *phase_q0_32,
                                    uint32_t *tuning_word_q0_32,
                                    uint32_t multiplier_q1_31);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_CHIRP_LOG_STEP_Q_H */
