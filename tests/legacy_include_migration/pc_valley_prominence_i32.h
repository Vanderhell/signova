#ifndef RM_VALLEY_PROMINENCE_I32_H
#define RM_VALLEY_PROMINENCE_I32_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Bounded contour prominence of a caller-identified strict local minimum.
 * Search at most max_radius samples per side. A lower sample stops that
 * side before the sample; signal/window edges end the search. Equal-height
 * minima do not stop a search. Invalid inputs leave *prominence unchanged. */
bool pc_valley_prominence_i32(const int32_t *samples, size_t count,
                              size_t valley_index, size_t max_radius,
                              uint32_t *prominence);

#endif
