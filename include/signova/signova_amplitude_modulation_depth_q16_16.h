#ifndef SIGNOVA_SIGNOVA_AMPLITUDE_MODULATION_DEPTH_Q16_16_H
#define SIGNOVA_SIGNOVA_AMPLITUDE_MODULATION_DEPTH_Q16_16_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* AM envelope depth = (high-low)/(high+low), unsigned Q16.16 in [0,1].
 * Requires 0 <= low <= high and high != 0. Invalid calls preserve output. */
bool signova_amplitude_modulation_depth_q16_16(uint32_t low, uint32_t high,
                                          uint32_t *depth_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_AMPLITUDE_MODULATION_DEPTH_Q16_16_H */
