#ifndef SIGNOVA_SIGNOVA_PULSE_BURST_DETECT_U32_H
#define SIGNOVA_SIGNOVA_PULSE_BURST_DETECT_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t window_start; uint32_t pulse_count; uint8_t initialized; } signova_pulse_burst_state;
/* Call once per pulse; a burst is min_pulses in [first_pulse, first_pulse+window). */
bool signova_pulse_burst_detect_u32(signova_pulse_burst_state *state, uint32_t now,
                               uint32_t window_ticks, uint32_t min_pulses,
                               bool *burst);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_PULSE_BURST_DETECT_U32_H */
