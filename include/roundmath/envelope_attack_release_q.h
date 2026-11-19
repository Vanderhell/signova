#ifndef PRIMITIVECORE_ENVELOPE_ATTACK_RELEASE_Q_H
#define PRIMITIVECORE_ENVELOPE_ATTACK_RELEASE_Q_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t magnitude;
    bool initialized;
} pc_envelope_attack_release_q_state;

#define RM_ENVELOPE_ATTACK_RELEASE_Q_STATE_INIT { 0u, false }

/* Update a full-wave envelope using Q0.16 attack/release coefficients. */
bool pc_envelope_attack_release_q(int32_t sample, uint32_t attack_q16, uint32_t release_q16,
                                  pc_envelope_attack_release_q_state *state);
#endif
