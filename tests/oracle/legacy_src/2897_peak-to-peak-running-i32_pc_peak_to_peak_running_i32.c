#include "pc_peak_to_peak_running_i32.h"

void pc_peak_to_peak_running_i32_reset(pc_peak_to_peak_running_i32_state *state)
{
    if (state == 0) return;
    state->minimum = 0;
    state->maximum = 0;
    state->initialized = false;
}

bool pc_peak_to_peak_running_i32_update(pc_peak_to_peak_running_i32_state *state,
                                        int32_t sample, uint32_t *span)
{
    int32_t minimum, maximum;
    uint32_t next_span;

    if (state == 0 || span == 0) return false;
    if (state->initialized) {
        if (state->minimum > state->maximum) return false;
        minimum = sample < state->minimum ? sample : state->minimum;
        maximum = sample > state->maximum ? sample : state->maximum;
    } else {
        minimum = sample;
        maximum = sample;
    }

    next_span = (uint32_t)((int64_t)maximum - (int64_t)minimum);
    state->minimum = minimum;
    state->maximum = maximum;
    state->initialized = true;
    *span = next_span;
    return true;
}

