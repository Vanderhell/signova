#include <signova/signova_pulse_burst_detect_u32.h>
#include <stddef.h>
bool signova_pulse_burst_detect_u32(signova_pulse_burst_state *state, uint32_t now,
                               uint32_t window_ticks, uint32_t min_pulses,
                               bool *burst)
{
    uint32_t elapsed;
    if (state == NULL || burst == NULL || window_ticks == 0u ||
        window_ticks > UINT32_MAX / 2u || min_pulses < 2u ||
        state->initialized > 1u ||
        (state->initialized != 0u && state->pulse_count == 0u)) return false;
    if (state->initialized == 0u) {
        state->window_start = now;
        state->pulse_count = 1u;
        state->initialized = 1u;
        *burst = false;
        return true;
    }
    elapsed = now - state->window_start;
    if (elapsed >= window_ticks || elapsed > UINT32_MAX / 2u) {
        state->window_start = now;
        state->pulse_count = 1u;
        *burst = false;
        return true;
    }
    if (state->pulse_count != UINT32_MAX) ++state->pulse_count;
    *burst = state->pulse_count >= min_pulses;
    return true;
}
