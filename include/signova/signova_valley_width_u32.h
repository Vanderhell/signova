#ifndef SIGNOVA_SIGNOVA_VALLEY_WIDTH_U32_H
#define SIGNOVA_SIGNOVA_VALLEY_WIDTH_U32_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Half-prominence width for a caller-selected strict local minimum.
 * Output is Q16.16 sample intervals. count must be <= 65536 and
 * max_radius bounds contour and crossing scans on each side. Intersections
 * are rounded independently to nearest-even Q16.16 positions. */
bool signova_valley_width_u32(const int32_t *samples, size_t count,
                         size_t valley_index, size_t max_radius,
                         uint32_t *width_q16_16);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_VALLEY_WIDTH_U32_H */
