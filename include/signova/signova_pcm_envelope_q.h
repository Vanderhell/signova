#ifndef SIGNOVA_SIGNOVA_PCM_ENVELOPE_Q_H
#define SIGNOVA_SIGNOVA_PCM_ENVELOPE_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Update caller-owned absolute PCM envelope with Q0.16 attack/release alphas. */
bool signova_pcm_envelope_q_experiment(int32_t sample, uint32_t attack_alpha_q16,
                                  uint32_t release_alpha_q16,
                                  uint32_t *envelope);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_PCM_ENVELOPE_Q_H */
