#ifndef SIGNOVA_SIGNOVA_WAVE_AMPLITUDE_SCALE_Q_H
#define SIGNOVA_SIGNOVA_WAVE_AMPLITUDE_SCALE_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Multiply a same-scale signed waveform sample by signed Q16.16 gain.
 * Round final value nearest-even; reject int32 output overflow atomically.
 */
bool signova_experiment_wave_amplitude_scale_q(int32_t sample,
                                          int32_t gain_q16_16,
                                          int32_t *scaled_sample);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_WAVE_AMPLITUDE_SCALE_Q_H */
