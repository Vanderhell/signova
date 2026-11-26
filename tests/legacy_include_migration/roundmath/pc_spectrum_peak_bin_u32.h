#ifndef RM_SPECTRUM_PEAK_BIN_U32_H
#define RM_SPECTRUM_PEAK_BIN_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Return lowest index of the maximum in a nonempty uint32 bin array. */
bool pc_spectrum_peak_bin_u32(const uint32_t *bins, uint32_t count,
                              uint32_t *peak_index);
#endif
