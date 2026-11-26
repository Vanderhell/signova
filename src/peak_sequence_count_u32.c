#include <stddef.h>
#include <signova/signova_peak_sequence_count_u32.h>

bool signova_peak_sequence_count_u32(const int32_t *samples, size_t count,
                                uint32_t *peak_count)
{
    uint32_t peaks = 0u;
    size_t i;

    if (peak_count == NULL || (count != 0u && samples == NULL)) return false;
    if (count < 3u) {
        *peak_count = 0u;
        return true;
    }

    for (i = 1u; i < count - 1u; ++i) {
        if (samples[i] > samples[i - 1u] && samples[i] > samples[i + 1u]) {
            if (peaks == UINT32_MAX) return false;
            ++peaks;
        }
    }
    *peak_count = peaks;
    return true;
}
