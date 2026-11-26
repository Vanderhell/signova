#ifndef SIGNOVA_SIGNOVA_DECAY_STEP_I32_H
#define SIGNOVA_SIGNOVA_DECAY_STEP_I32_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>

/* Reduce the magnitude of value toward zero by decay_per_update, saturating
 * at zero and preserving the sign. decay_per_update is in raw integer units. */
int32_t signova_decay_step_i32(int32_t value, uint32_t decay_per_update);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_DECAY_STEP_I32_H */
