#ifndef RM_PCM_ENVELOPE_Q_EXPERIMENT_H
#define RM_PCM_ENVELOPE_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
/* Update caller-owned absolute PCM envelope with Q0.16 attack/release alphas. */
bool pc_pcm_envelope_q_experiment(int32_t sample, uint32_t attack_alpha_q16,
                                  uint32_t release_alpha_q16,
                                  uint32_t *envelope);
#endif
