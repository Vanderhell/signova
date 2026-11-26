#ifndef SIGNOVA_SIGNOVA_AC_PEAK_Q15_EXPERIMENT_H
#define SIGNOVA_SIGNOVA_AC_PEAK_Q15_EXPERIMENT_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

/*
 * Return max(abs(sample - exact_block_mean)) in Q15 raw sample codes,
 * rounded to nearest-even. Accepts 1..256 signed Q15 int16 samples.
 * Output uses uint32 because valid AC deviation can exceed INT16_MAX.
 * Invalid pointers/count return false and preserve *peak_q15.
 */
bool signova_ac_peak_q15_experiment(const int16_t *samples, uint16_t count,
                               uint32_t *peak_q15);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_AC_PEAK_Q15_EXPERIMENT_H */
