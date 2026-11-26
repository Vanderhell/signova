#include <signova/signova_envelope_attack_release_q.h>
#include <assert.h>
#include <limits.h>
#include <stddef.h>

int main(void)
{
    signova_envelope_attack_release_q_state s = SIGNOVA_ENVELOPE_ATTACK_RELEASE_Q_STATE_INIT;
    signova_envelope_attack_release_q_state bad = { UINT32_MAX, true }, old = bad;
    assert(signova_envelope_attack_release_q(0, 0u, 0u, &s) && s.magnitude == 0u);
    assert(signova_envelope_attack_release_q(100, 32768u, 32768u, &s) && s.magnitude == 50u);
    assert(signova_envelope_attack_release_q(0, 32768u, 32768u, &s) && s.magnitude == 25u);
    s = (signova_envelope_attack_release_q_state){0u, true};
    assert(signova_envelope_attack_release_q(3, 32768u, 0u, &s) && s.magnitude == 2u); /* 1.5 ties to even. */
    assert(signova_envelope_attack_release_q(INT32_MIN, 65536u, 65536u, &s) && s.magnitude == UINT32_C(0x80000000));
    assert(signova_envelope_attack_release_q(0, 65536u, 65536u, &s) && s.magnitude == 0u);
    s = (signova_envelope_attack_release_q_state){7u, true};
    assert(signova_envelope_attack_release_q(100, 0u, 0u, &s) && s.magnitude == 7u);
    s = (signova_envelope_attack_release_q_state){0u, false};
    assert(signova_envelope_attack_release_q(-9, 0u, 0u, &s) && s.magnitude == 9u); /* First sample initializes immediately. */
    s = (signova_envelope_attack_release_q_state){4u, true};
    assert(!signova_envelope_attack_release_q(8, 65537u, 1u, &s) && s.magnitude == 4u);
    assert(!signova_envelope_attack_release_q(8, 1u, 1u, NULL));
    assert(!signova_envelope_attack_release_q(8, 1u, 1u, &bad) && bad.magnitude == old.magnitude && bad.initialized == old.initialized);
    return 0;
}
