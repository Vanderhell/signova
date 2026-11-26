#ifndef RM_EXPERIMENT_FFT_BUTTERFLY_Q_H
#define RM_EXPERIMENT_FFT_BUTTERFLY_Q_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { int16_t real_q15; int16_t imag_q15; } pc_experiment_complex_q15;
typedef struct { int32_t real_q15; int32_t imag_q15; } pc_experiment_twiddle_q15;
typedef struct { int32_t real_q15; int32_t imag_q15; } pc_experiment_complex_wide_q15;
bool pc_experiment_fft_butterfly_q(const pc_experiment_complex_q15 *a, const pc_experiment_complex_q15 *b, const pc_experiment_twiddle_q15 *w, pc_experiment_complex_wide_q15 *out_a, pc_experiment_complex_wide_q15 *out_b);
#endif
