#ifndef SIGNOVA_SIGNOVA_SIGNAL_CLEARANCE_FACTOR_Q_H
#define SIGNOVA_SIGNOVA_SIGNAL_CLEARANCE_FACTOR_Q_H

#ifdef __cplusplus
extern "C" {
#endif

/* Compute the implemented clearance-factor estimate in unsigned Q16.16 output form. Accepts 1..64 signed 16-bit samples and fails for an all-zero block. */
#ifndef SIGNOVA_COLLECTION2_SIGNAL_CLEARANCE_FACTOR_Q_H
#define SIGNOVA_COLLECTION2_SIGNAL_CLEARANCE_FACTOR_Q_H
#include <stdbool.h>
#include <stdint.h>
bool signova_signal_clearance_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SIGNAL_CLEARANCE_FACTOR_Q_H */
