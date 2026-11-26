#ifndef SIGNOVA_SIGNOVA_SIGNAL_CLIP_COUNT_U32_H
#define SIGNOVA_SIGNOVA_SIGNAL_CLIP_COUNT_U32_H

#ifdef __cplusplus
extern "C" {
#endif

/* Count samples equal to either signed 32-bit endpoint (`INT32_MIN` or `INT32_MAX`). Empty input is accepted with a null sample pointer and yields zero. */
#ifndef SIGNOVA_COLLECTION2_SIGNAL_CLIP_COUNT_U32_H
#define SIGNOVA_COLLECTION2_SIGNAL_CLIP_COUNT_U32_H
#include <stdbool.h>
#include <stdint.h>
bool signova_signal_clip_count_u32(const int32_t *samples,uint32_t count,uint32_t *clipped);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SIGNAL_CLIP_COUNT_U32_H */
