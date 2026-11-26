#ifndef SIGNOVA_SIGNOVA_SIGNAL_FORM_FACTOR_Q_H
#define SIGNOVA_SIGNOVA_SIGNAL_FORM_FACTOR_Q_H

#ifdef __cplusplus
extern "C" {
#endif

/* Compute the implemented signal form-factor estimate from the ratio of RMS magnitude to mean absolute magnitude, returned as unsigned Q16.16. Accepts 1..256 signed 16-bit samples and rejects an all-zero block. */
#ifndef SIGNOVA_COLLECTION2_SIGNAL_FORM_FACTOR_Q_H
#define SIGNOVA_COLLECTION2_SIGNAL_FORM_FACTOR_Q_H
#include <stdbool.h>
#include <stdint.h>
bool signova_signal_form_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SIGNAL_FORM_FACTOR_Q_H */
