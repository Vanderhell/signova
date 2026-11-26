#ifndef SIGNOVA_SIGNOVA_PCM_PEAK_TO_PEAK_I32_H
#define SIGNOVA_SIGNOVA_PCM_PEAK_TO_PEAK_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Return max(sample)-min(sample) for a nonempty signed int32 block.
 * Null/empty input returns false and preserves *span. */
bool signova_pcm_peak_to_peak_i32(const int32_t *samples, size_t count,
                             uint32_t *span);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_PCM_PEAK_TO_PEAK_I32_H */
