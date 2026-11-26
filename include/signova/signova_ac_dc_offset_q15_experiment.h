#ifndef SIGNOVA_SIGNOVA_AC_DC_OFFSET_Q15_EXPERIMENT_H
#define SIGNOVA_SIGNOVA_AC_DC_OFFSET_Q15_EXPERIMENT_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

/*
 * Estimate the DC offset of a signed Q15 int16 block as its arithmetic mean,
 * rounded to nearest-even raw Q15 code. Count must be 1..256.
 * Invalid pointers/count return false and preserve *offset_q15.
 */
bool signova_ac_dc_offset_q15_experiment(const int16_t *samples, uint16_t count,
                                    int32_t *offset_q15);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_AC_DC_OFFSET_Q15_EXPERIMENT_H */
