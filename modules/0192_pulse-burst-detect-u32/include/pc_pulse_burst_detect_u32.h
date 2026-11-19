#ifndef RM_PULSE_BURST_DETECT_U32_H
#define RM_PULSE_BURST_DETECT_U32_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t window_start; uint32_t pulse_count; uint8_t initialized; } pc_pulse_burst_state;
/* Call once per pulse; a burst is min_pulses in [first_pulse, first_pulse+window). */
bool pc_pulse_burst_detect_u32(pc_pulse_burst_state *state, uint32_t now,
                               uint32_t window_ticks, uint32_t min_pulses,
                               bool *burst);
#endif
