#ifndef SIGNOVA_SIGNOVA_BOXCAR_FILTER_I32_H
#define SIGNOVA_SIGNOVA_BOXCAR_FILTER_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Return nearest-even mean of 1..255 caller-owned signed samples. No state
 * is retained; false for null pointers or count==0, without writing output. */
bool signova_boxcar_filter_i32(const int32_t *samples, uint8_t count, int32_t *output);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_BOXCAR_FILTER_I32_H */
