#include <stddef.h>
#include <signova/signova_pcm_peak_to_peak_i32.h>

bool signova_pcm_peak_to_peak_i32(const int32_t *samples, size_t count,
                             uint32_t *span)
{
    int32_t minimum, maximum;
    size_t i;
    if (samples == NULL || span == NULL || count == 0u) return false;
    minimum = samples[0];
    maximum = samples[0];
    for (i = 1u; i < count; ++i) {
        if (samples[i] < minimum) minimum = samples[i];
        if (samples[i] > maximum) maximum = samples[i];
    }
    *span = (uint32_t)((int64_t)maximum - (int64_t)minimum);
    return true;
}
