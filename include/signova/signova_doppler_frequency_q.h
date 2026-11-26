#ifndef SIGNOVA_SIGNOVA_DOPPLER_FREQUENCY_Q_H
#define SIGNOVA_SIGNOVA_DOPPLER_FREQUENCY_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Narrowband monostatic radar inverse of signova_doppler_velocity_q.
 * Input velocity is signed Q16.16 m/s, abs(raw) <= 1,000,000,000;
 * carrier is 100,000..100,000,000 kHz. Output signed Doppler Hz,
 * nearest ties-to-even. Positive velocity maps to positive shift by convention.
 * Invalid input leaves output unchanged. */
bool signova_doppler_frequency_q(int32_t velocity_q16_16_m_s, uint32_t carrier_khz,
                            int32_t *doppler_hz);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_DOPPLER_FREQUENCY_Q_H */
