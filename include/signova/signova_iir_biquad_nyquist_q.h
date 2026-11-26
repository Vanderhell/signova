#ifndef SIGNOVA_SIGNOVA_IIR_BIQUAD_NYQUIST_Q_H
#define SIGNOVA_SIGNOVA_IIR_BIQUAD_NYQUIST_Q_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

bool signova_iir_biquad_nyquist_q(int32_t b0_q, int32_t b1_q, int32_t b2_q,
                             int32_t a0_q, int32_t a1_q, int32_t a2_q,
                             unsigned fractional_bits, int32_t *gain_q);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_IIR_BIQUAD_NYQUIST_Q_H */
