#ifndef SIGNOVA_SIGNOVA_PULSE_TRAIN_COUNT_U32_H
#define SIGNOVA_SIGNOVA_PULSE_TRAIN_COUNT_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t last_pulse; uint32_t count; uint8_t initialized; } signova_pulse_train_state;
/* Call once per pulse; gaps <= max_gap remain in the same train. */
bool signova_pulse_train_count_u32(signova_pulse_train_state *state, uint32_t now,
                              uint32_t max_gap, uint32_t *count);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_PULSE_TRAIN_COUNT_U32_H */
