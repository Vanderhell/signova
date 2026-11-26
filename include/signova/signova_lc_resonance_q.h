#ifndef SIGNOVA_SIGNOVA_LC_RESONANCE_Q_H
#define SIGNOVA_SIGNOVA_LC_RESONANCE_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* LC resonance: L in whole millihenries, C in whole microfarads,
 * output Q16.16 hertz. Failure preserves *frequency_hz_q16_16. */
bool signova_lc_resonance_q(uint32_t inductance_mH, uint32_t capacitance_uF,
                       uint32_t *frequency_hz_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_LC_RESONANCE_Q_H */
