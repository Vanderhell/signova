#ifndef RM_LC_RESONANCE_Q_H
#define RM_LC_RESONANCE_Q_H
#include <stdbool.h>
#include <stdint.h>

/* LC resonance: L in whole millihenries, C in whole microfarads,
 * output Q16.16 hertz. Failure preserves *frequency_hz_q16_16. */
bool pc_lc_resonance_q(uint32_t inductance_mH, uint32_t capacitance_uF,
                       uint32_t *frequency_hz_q16_16);
#endif
