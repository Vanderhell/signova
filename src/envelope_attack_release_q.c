#include <signova/signova_envelope_attack_release_q.h>
#include <stddef.h>

static uint32_t step_rne(uint32_t difference, uint32_t coefficient_q16)
{
    uint64_t product = (uint64_t)difference * coefficient_q16;
    uint64_t whole = product >> 16;
    uint32_t remainder = (uint32_t)(product & UINT64_C(0xffff));
    if (remainder > UINT32_C(0x8000) || (remainder == UINT32_C(0x8000) && (whole & 1u) != 0u)) ++whole;
    return (uint32_t)whole;
}

bool signova_envelope_attack_release_q(int32_t sample, uint32_t attack_q16, uint32_t release_q16,
                                  signova_envelope_attack_release_q_state *state)
{
    uint32_t target, difference, coefficient, step;
    if (state == NULL || attack_q16 > 65536u || release_q16 > 65536u ||
        (state->initialized && state->magnitude > UINT32_C(0x80000000))) return false;
    target = sample < 0 ? UINT32_C(0) - (uint32_t)sample : (uint32_t)sample;
    if (!state->initialized) {
        state->magnitude = target;
        state->initialized = true;
        return true;
    }
    if (target >= state->magnitude) {
        difference = target - state->magnitude;
        coefficient = attack_q16;
        step = step_rne(difference, coefficient);
        state->magnitude += step;
    } else {
        difference = state->magnitude - target;
        coefficient = release_q16;
        step = step_rne(difference, coefficient);
        state->magnitude -= step;
    }
    return true;
}
