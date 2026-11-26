#ifndef SIGNOVA_SIGNOVA_PEAK_PROMINENCE_I32_H
#define SIGNOVA_SIGNOVA_PEAK_PROMINENCE_I32_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Bounded contour prominence of a caller-identified strict local maximum.
 * Search at most max_radius samples per side. A higher sample stops that
 * side before the sample; the signal edge/window edge ends the search.
 * Equal-height peaks do not stop a search. Invalid arguments or a non-strict
 * peak return false and leave *prominence unchanged. */
bool signova_peak_prominence_i32(const int32_t *samples, size_t count,
                            size_t peak_index, size_t max_radius,
                            uint32_t *prominence);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_PEAK_PROMINENCE_I32_H */
