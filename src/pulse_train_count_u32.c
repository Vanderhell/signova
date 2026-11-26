#include <signova/signova_pulse_train_count_u32.h>
#include <stddef.h>
bool signova_pulse_train_count_u32(signova_pulse_train_state *state, uint32_t now,
                              uint32_t max_gap, uint32_t *count)
{
    uint32_t elapsed;
    if (state == NULL || count == NULL || max_gap == 0u ||
        max_gap > UINT32_MAX / 2u || state->initialized > 1u ||
        (state->initialized != 0u && state->count == 0u)) return false;
    if (state->initialized == 0u) {
        state->last_pulse = now;
        state->count = 1u;
        state->initialized = 1u;
        *count = 1u;
        return true;
    }
    elapsed = now - state->last_pulse;
    state->last_pulse = now;
    if (elapsed > max_gap || elapsed > UINT32_MAX / 2u) {
        state->count = 1u;
    } else if (state->count != UINT32_MAX) {
        ++state->count;
    }
    *count = state->count;
    return true;
}
