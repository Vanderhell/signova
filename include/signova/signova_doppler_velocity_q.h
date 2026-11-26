#ifndef SIGNOVA_SIGNOVA_DOPPLER_VELOCITY_Q_H
#define SIGNOVA_SIGNOVA_DOPPLER_VELOCITY_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Narrowband monostatic radar. Doppler shift in Hz, carrier in kHz.
 * Domain: abs(doppler_hz) <= 100000; carrier_khz >= 100000.
 * Output is signed Q16.16 metres/second; positive Doppler means positive
 * radial velocity by API convention (invert sign if sensor convention differs).
 * Nearest, ties to even. Invalid inputs leave output unchanged. */
bool signova_doppler_velocity_q(int32_t doppler_hz, uint32_t carrier_khz,
                           int64_t *velocity_q16_16_m_s);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_DOPPLER_VELOCITY_Q_H */
