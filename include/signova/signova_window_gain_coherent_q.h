#ifndef SIGNOVA_SIGNOVA_WINDOW_GAIN_COHERENT_Q_H
#define SIGNOVA_SIGNOVA_WINDOW_GAIN_COHERENT_Q_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Return nearest-even average of count signed Q-format window coefficients.
 * The result has the same fractional scale as each input coefficient.
 * count must be in 1..UINT32_MAX. Failure leaves *gain_q unchanged. */
bool signova_window_gain_coherent_q(const int32_t *weights_q, size_t count,
                               int32_t *gain_q);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_WINDOW_GAIN_COHERENT_Q_H */
