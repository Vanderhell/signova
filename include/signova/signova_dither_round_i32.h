#ifndef SIGNOVA_SIGNOVA_DITHER_ROUND_I32_H
#define SIGNOVA_SIGNOVA_DITHER_ROUND_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Stochastically round to adjacent step multiples using caller-supplied uniform sample. */
bool signova_dither_round_i32(int32_t value, int32_t step,
                         uint32_t random_below_step, int32_t *rounded);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_DITHER_ROUND_I32_H */
