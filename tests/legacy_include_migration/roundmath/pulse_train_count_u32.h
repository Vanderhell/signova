#ifndef RM_PULSE_TRAIN_COUNT_U32_H
#define RM_PULSE_TRAIN_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t last_pulse; uint32_t count; uint8_t initialized; } pc_pulse_train_state;
/* Call once per pulse; gaps <= max_gap remain in the same train. */
bool pc_pulse_train_count_u32(pc_pulse_train_state *state, uint32_t now,
                              uint32_t max_gap, uint32_t *count);
#endif
