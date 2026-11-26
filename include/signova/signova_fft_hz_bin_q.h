#ifndef SIGNOVA_SIGNOVA_FFT_HZ_BIN_Q_H
#define SIGNOVA_SIGNOVA_FFT_HZ_BIN_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Map 0<=frequency<sample_rate to a Q16 full-spectrum bin coordinate:
 * round_even(frequency*transform_length*65536/sample_rate). */
bool signova_fft_hz_bin_q(uint32_t frequency_hz, uint32_t sample_rate_hz,
                     uint32_t transform_length, uint32_t *bin_q16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FFT_HZ_BIN_Q_H */
