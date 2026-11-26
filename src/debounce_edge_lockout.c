#include <signova/signova_debounce_edge_lockout.h>
#include <stddef.h>
bool signova_debounce_edge_lockout(signova_debounce_edge_lockout_state *state,
                              uint32_t now, uint32_t lockout,
                              bool sample, bool *stable)
{
    uint32_t elapsed;
    if (state == NULL || stable == NULL || lockout > UINT32_MAX / 2u ||
        state->initialized > 1u) return false;
    if (sample == *stable) return true;
    if (!state->initialized || lockout == 0u) {
        *stable = sample;
        state->edge_time = now;
        state->initialized = 1u;
        return true;
    }
    elapsed = now - state->edge_time;
    if (elapsed > UINT32_MAX / 2u) {
        state->edge_time = now;
    } else if (elapsed >= lockout) {
        *stable = sample;
        state->edge_time = now;
    }
    return true;
}
