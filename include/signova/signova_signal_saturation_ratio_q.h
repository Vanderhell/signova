#ifndef SIGNOVA_SIGNOVA_SIGNAL_SATURATION_RATIO_Q_H
#define SIGNOVA_SIGNOVA_SIGNAL_SATURATION_RATIO_Q_H

#ifdef __cplusplus
extern "C" {
#endif

/* Return the fraction of samples equal to `INT32_MIN` or `INT32_MAX` in unsigned Q16.16, rounded to nearest-even. Requires a nonempty input block. */
#ifndef SIGNOVA_COLLECTION2_SIGNAL_SATURATION_RATIO_Q_H
#define SIGNOVA_COLLECTION2_SIGNAL_SATURATION_RATIO_Q_H
#include <stdbool.h>
#include <stdint.h>
bool signova_signal_saturation_ratio_q(const int32_t *samples,uint32_t count,uint32_t *q16_16);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SIGNAL_SATURATION_RATIO_Q_H */
