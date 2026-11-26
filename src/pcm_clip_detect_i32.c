#include <signova/signova_pcm_clip_detect_i32.h>
#include <limits.h>
#include <stddef.h>

bool signova_pcm_clip_detect_i32_experiment(const int32_t *samples, uint32_t count,
                                       bool *rail_hit)
{
    uint32_t i;
    if (samples == NULL || count == 0u || rail_hit == NULL) return false;
    for (i = 0u; i < count; ++i) {
        if (samples[i] == INT32_MIN || samples[i] == INT32_MAX) {
            *rail_hit = true;
            return true;
        }
    }
    *rail_hit = false;
    return true;
}
