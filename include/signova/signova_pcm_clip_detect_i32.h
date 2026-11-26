#ifndef SIGNOVA_SIGNOVA_PCM_CLIP_DETECT_I32_H
#define SIGNOVA_SIGNOVA_PCM_CLIP_DETECT_I32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
/* Report whether a block contains either signed int32 endpoint. */
bool signova_pcm_clip_detect_i32_experiment(const int32_t *samples, uint32_t count,
                                      bool *rail_hit);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_PCM_CLIP_DETECT_I32_H */
