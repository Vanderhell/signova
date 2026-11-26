#ifndef SIGNOVA_SIGNOVA_SIGNAL_IMPULSE_FACTOR_Q_H
#define SIGNOVA_SIGNOVA_SIGNAL_IMPULSE_FACTOR_Q_H

#ifdef __cplusplus
extern "C" {
#endif

/* Compute the peak absolute magnitude divided by mean absolute magnitude, returned as unsigned Q16.16 using integer truncation. Accepts 1..256 signed 16-bit samples and rejects an all-zero block. */
#ifndef SIGNOVA_COLLECTION2_SIGNAL_IMPULSE_FACTOR_Q_H
#define SIGNOVA_COLLECTION2_SIGNAL_IMPULSE_FACTOR_Q_H
#include <stdbool.h>
#include <stdint.h>
bool signova_signal_impulse_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SIGNAL_IMPULSE_FACTOR_Q_H */
