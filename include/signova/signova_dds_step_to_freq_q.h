#ifndef SIGNOVA_SIGNOVA_DDS_STEP_TO_FREQ_Q_H
#define SIGNOVA_SIGNOVA_DDS_STEP_TO_FREQ_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Convert a Nyquist-limited Q0.32 DDS increment to unsigned Q16 Hz.
 * frequency_q16 = round_even(step_q0_32 * sample_rate_hz / 2^16).
 * Reject step > 0x80000000 or an unrepresentable output. On failure leave
 * *frequency_q16 unchanged. */
bool signova_dds_step_to_freq_q(uint32_t step_q0_32, uint32_t sample_rate_hz,
                           uint32_t *frequency_q16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_DDS_STEP_TO_FREQ_Q_H */
