#ifndef RM_PEAK_TO_PEAK_RUNNING_I32_H
#define RM_PEAK_TO_PEAK_RUNNING_I32_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int32_t minimum;
    int32_t maximum;
    bool initialized;
} pc_peak_to_peak_running_i32_state;

/* Reset to an empty lifetime range. A null state is ignored. */
void pc_peak_to_peak_running_i32_reset(pc_peak_to_peak_running_i32_state *state);

/* Include sample in the lifetime extrema and return the new span. State and
 * span must not overlap. Null arguments or malformed initialized state return
 * false without modifying either object. */
bool pc_peak_to_peak_running_i32_update(pc_peak_to_peak_running_i32_state *state,
                                        int32_t sample, uint32_t *span);

#endif
