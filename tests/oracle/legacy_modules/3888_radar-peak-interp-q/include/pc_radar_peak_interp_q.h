#ifndef RM_RADAR_PEAK_INTERP_Q_H
#define RM_RADAR_PEAK_INTERP_Q_H
#include <stdbool.h>
#include <stdint.h>
/* TI-style local range peak correction. Inputs are uint32 linear magnitudes
 * ordered left, center, right; center must be >= both neighbors and total
 * magnitude nonzero. Output is signed Q16.16 bin offset using P=7/4:
 * delta = P*(right-left)/(left+center+right), rounded nearest-even.
 * Failure leaves output unchanged. */
bool pc_radar_peak_interp_q(uint32_t left, uint32_t center, uint32_t right,
                            int32_t *delta_q16_16);
#endif
