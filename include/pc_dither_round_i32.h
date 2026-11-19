#ifndef RM_DITHER_ROUND_I32_H
#define RM_DITHER_ROUND_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Stochastically round to adjacent step multiples using caller-supplied uniform sample. */
bool pc_dither_round_i32(int32_t value, int32_t step,
                         uint32_t random_below_step, int32_t *rounded);
#endif
