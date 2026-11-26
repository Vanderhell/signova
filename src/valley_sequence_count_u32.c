#include <stddef.h>
#include <signova/signova_valley_sequence_count_u32.h>

bool signova_valley_sequence_count_u32(const int32_t *samples, size_t count,
                                  uint32_t *valley_count)
{
    uint32_t valleys = 0u;
    size_t i;

    if (valley_count == NULL || (count != 0u && samples == NULL)) return false;
    if (count < 3u) {
        *valley_count = 0u;
        return true;
    }

    for (i = 1u; i < count - 1u; ++i) {
        if (samples[i] < samples[i - 1u] && samples[i] < samples[i + 1u]) {
            if (valleys == UINT32_MAX) return false;
            ++valleys;
        }
    }
    *valley_count = valleys;
    return true;
}
