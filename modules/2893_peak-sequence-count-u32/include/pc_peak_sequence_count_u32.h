#ifndef RM_PEAK_SEQUENCE_COUNT_U32_H
#define RM_PEAK_SEQUENCE_COUNT_U32_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Count strict interior local maxima in a finite int32 sequence.
 * Endpoints and equal-height plateaus are not counted. Empty input may use
 * samples == NULL and returns zero. Other nonempty input requires samples.
 * If the count exceeds UINT32_MAX, return false and preserve *peak_count. */
bool pc_peak_sequence_count_u32(const int32_t *samples, size_t count,
                                uint32_t *peak_count);

#endif
