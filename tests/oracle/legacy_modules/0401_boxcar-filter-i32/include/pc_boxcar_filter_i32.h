#ifndef RM_BOXCAR_FILTER_I32_H
#define RM_BOXCAR_FILTER_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Return nearest-even mean of 1..255 caller-owned signed samples. No state
 * is retained; false for null pointers or count==0, without writing output. */
bool pc_boxcar_filter_i32(const int32_t *samples, uint8_t count, int32_t *output);
#endif
