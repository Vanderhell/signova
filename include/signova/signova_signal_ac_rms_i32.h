#ifndef SIGNOVA_SIGNOVA_SIGNAL_AC_RMS_I32_H
#define SIGNOVA_SIGNOVA_SIGNAL_AC_RMS_I32_H

#ifdef __cplusplus
extern "C" {
#endif

/* Compute the population RMS deviation of up to 256 signed 16-bit samples after removing their arithmetic mean; result is rounded to nearest-even. */
#ifndef SIGNOVA_COLLECTION2_SIGNAL_AC_RMS_I32_H
#define SIGNOVA_COLLECTION2_SIGNAL_AC_RMS_I32_H
#include <stdbool.h>
#include <stdint.h>
bool signova_signal_ac_rms_i32(const int16_t *samples,uint16_t count,uint32_t *rms);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SIGNAL_AC_RMS_I32_H */
