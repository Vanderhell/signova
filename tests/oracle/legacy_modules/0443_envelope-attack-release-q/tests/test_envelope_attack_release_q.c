#include <stddef.h>
#include "envelope_attack_release_q.h"
#include <assert.h>
#include <limits.h>

int main(void)
{
    pc_envelope_attack_release_q_state s = RM_ENVELOPE_ATTACK_RELEASE_Q_STATE_INIT;
    pc_envelope_attack_release_q_state bad = { UINT32_MAX, true }, old = bad;
    assert(pc_envelope_attack_release_q(0, 0u, 0u, &s) && s.magnitude == 0u);
    assert(pc_envelope_attack_release_q(100, 32768u, 32768u, &s) && s.magnitude == 50u);
    assert(pc_envelope_attack_release_q(0, 32768u, 32768u, &s) && s.magnitude == 25u);
    s = (pc_envelope_attack_release_q_state){0u, true};
    assert(pc_envelope_attack_release_q(3, 32768u, 0u, &s) && s.magnitude == 2u); /* 1.5 ties to even. */
    assert(pc_envelope_attack_release_q(INT32_MIN, 65536u, 65536u, &s) && s.magnitude == UINT32_C(0x80000000));
    assert(pc_envelope_attack_release_q(0, 65536u, 65536u, &s) && s.magnitude == 0u);
    s = (pc_envelope_attack_release_q_state){7u, true};
    assert(pc_envelope_attack_release_q(100, 0u, 0u, &s) && s.magnitude == 7u);
    s = (pc_envelope_attack_release_q_state){0u, false};
    assert(pc_envelope_attack_release_q(-9, 0u, 0u, &s) && s.magnitude == 9u); /* First sample initializes immediately. */
    s = (pc_envelope_attack_release_q_state){4u, true};
    assert(!pc_envelope_attack_release_q(8, 65537u, 1u, &s) && s.magnitude == 4u);
    assert(!pc_envelope_attack_release_q(8, 1u, 1u, NULL));
    assert(!pc_envelope_attack_release_q(8, 1u, 1u, &bad) && bad.magnitude == old.magnitude && bad.initialized == old.initialized);
    return 0;
}
