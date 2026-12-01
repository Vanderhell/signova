#ifndef SIGNOVA_SIGNOVA_FFT_BUTTERFLY_Q_H
#define SIGNOVA_SIGNOVA_FFT_BUTTERFLY_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
typedef struct { int16_t real_q15; int16_t imag_q15; } signova_complex_q15;
typedef struct { int32_t real_q15; int32_t imag_q15; } signova_twiddle_q15;
typedef struct { int32_t real_q15; int32_t imag_q15; } signova_complex_wide_q15;
bool signova_fft_butterfly_q(const signova_complex_q15 *a, const signova_complex_q15 *b, const signova_twiddle_q15 *w, signova_complex_wide_q15 *out_a, signova_complex_wide_q15 *out_b);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FFT_BUTTERFLY_Q_H */
