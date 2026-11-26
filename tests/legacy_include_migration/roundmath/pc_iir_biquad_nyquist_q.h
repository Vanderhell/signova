#ifndef RM_IIR_BIQUAD_NYQUIST_Q_H
#define RM_IIR_BIQUAD_NYQUIST_Q_H

#include <stdbool.h>
#include <stdint.h>

bool pc_iir_biquad_nyquist_q(int32_t b0_q, int32_t b1_q, int32_t b2_q,
                             int32_t a0_q, int32_t a1_q, int32_t a2_q,
                             unsigned fractional_bits, int32_t *gain_q);

#endif
