#ifndef SIGNOVA_SIGNOVA_SPECTRUM_PEAK_BIN_U32_H
#define SIGNOVA_SIGNOVA_SPECTRUM_PEAK_BIN_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Return lowest index of the maximum in a nonempty uint32 bin array. */
bool signova_spectrum_peak_bin_u32(const uint32_t *bins, uint32_t count,
                              uint32_t *peak_index);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SPECTRUM_PEAK_BIN_U32_H */
