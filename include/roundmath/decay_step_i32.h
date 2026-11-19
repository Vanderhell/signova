#ifndef RM_DECAY_STEP_I32_H
#define RM_DECAY_STEP_I32_H

#include <stdint.h>

/* Reduce the magnitude of value toward zero by decay_per_update, saturating
 * at zero and preserving the sign. decay_per_update is in raw integer units. */
int32_t pc_decay_step_i32(int32_t value, uint32_t decay_per_update);

#endif
