#ifndef SIGNOVA_SIGNOVA_ENVELOPE_ATTACK_RELEASE_Q_H
#define SIGNOVA_SIGNOVA_ENVELOPE_ATTACK_RELEASE_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t magnitude;
    bool initialized;
} signova_envelope_attack_release_q_state;

#define SIGNOVA_ENVELOPE_ATTACK_RELEASE_Q_STATE_INIT { 0u, false }

/* Update a full-wave envelope using Q0.16 attack/release coefficients. */
bool signova_envelope_attack_release_q(int32_t sample, uint32_t attack_q16, uint32_t release_q16,
                                  signova_envelope_attack_release_q_state *state);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_ENVELOPE_ATTACK_RELEASE_Q_H */
