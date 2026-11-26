#ifndef SIGNOVA_SIGNOVA_FREQUENCY_BIN_ERROR_Q_H
#define SIGNOVA_SIGNOVA_FREQUENCY_BIN_ERROR_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Return signed fractional-bin residual with 16 fractional bits for f in [0, fs).
 * Continuous bin coordinate is frequency_hz * transform_length / sample_rate_hz.
 * Subtract its nearest-even integer bin before modulo wrapping, so residual is
 * circular and lies in [-0.5,+0.5] bins (raw range -32768..32768).
 * Invalid inputs fail unchanged. */
bool signova_frequency_bin_error_q(uint32_t frequency_hz, uint32_t sample_rate_hz,
                              uint32_t transform_length, int32_t *error_q16);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FREQUENCY_BIN_ERROR_Q_H */
