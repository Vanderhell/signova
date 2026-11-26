#ifndef RM_VIBRATION_CREST_Q_H
#define RM_VIBRATION_CREST_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Q16.16 floor(max(abs(samples))/sqrt(mean(samples^2))) for 1..64 int16s.
 * Null pointers, invalid count, or an all-zero block fail transactionally. */
bool pc_vibration_crest_q(const int16_t *samples, uint16_t count,
                          uint32_t *crest_q16_16);
#endif
