#ifndef SIGNOVA_SIGNOVA_RC_CUTOFF_Q_H
#define SIGNOVA_SIGNOVA_RC_CUTOFF_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* First-order RC pole: R in ohms, C in nanofarads, output Q16.16 hertz.
 * Uses K=round_even(1e9*65536/(2*pi)); failure preserves *cutoff_hz_q16_16. */
bool signova_rc_cutoff_q(uint32_t resistance_ohm, uint32_t capacitance_nf,
                    uint32_t *cutoff_hz_q16_16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_RC_CUTOFF_Q_H */
