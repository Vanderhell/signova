#ifndef SIGNOVA_SIGNOVA_SIGNAL_ABS_MEAN_I32_H
#define SIGNOVA_SIGNOVA_SIGNAL_ABS_MEAN_I32_H

#ifdef __cplusplus
extern "C" {
#endif

/* Compute the arithmetic mean of absolute signed samples, rounded to nearest-even. Uses widened magnitude conversion so `INT32_MIN` is representable. */
#ifndef SIGNOVA_COLLECTION2_SIGNAL_ABS_MEAN_I32_H
#define SIGNOVA_COLLECTION2_SIGNAL_ABS_MEAN_I32_H
#include <stdbool.h>
#include <stdint.h>
bool signova_signal_abs_mean_i32(const int32_t *samples, uint32_t count, uint32_t *mean);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SIGNAL_ABS_MEAN_I32_H */
