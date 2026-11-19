#ifndef RM_AMPLITUDE_MODULATION_DEPTH_Q16_16_H
#define RM_AMPLITUDE_MODULATION_DEPTH_Q16_16_H
#include <stdbool.h>
#include <stdint.h>

/* AM envelope depth = (high-low)/(high+low), unsigned Q16.16 in [0,1].
 * Requires 0 <= low <= high and high != 0. Invalid calls preserve output. */
bool pc_amplitude_modulation_depth_q16_16(uint32_t low, uint32_t high,
                                          uint32_t *depth_q16_16);
#endif
