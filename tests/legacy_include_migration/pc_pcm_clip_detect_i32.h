#ifndef RM_PCM_CLIP_DETECT_I32_EXPERIMENT_H
#define RM_PCM_CLIP_DETECT_I32_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
/* Report whether a block contains either signed int32 endpoint. */
bool pc_pcm_clip_detect_i32_experiment(const int32_t *samples, uint32_t count,
                                      bool *rail_hit);
#endif
