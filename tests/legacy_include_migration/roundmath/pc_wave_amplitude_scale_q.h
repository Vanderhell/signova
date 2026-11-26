#ifndef RM_EXPERIMENT_WAVE_AMPLITUDE_SCALE_Q_H
#define RM_EXPERIMENT_WAVE_AMPLITUDE_SCALE_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Multiply a same-scale signed waveform sample by signed Q16.16 gain.
 * Round final value nearest-even; reject int32 output overflow atomically.
 */
bool pc_experiment_wave_amplitude_scale_q(int32_t sample,
                                          int32_t gain_q16_16,
                                          int32_t *scaled_sample);
#endif
