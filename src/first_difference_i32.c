#include <stddef.h>
#include <signova/signova_first_difference_i32.h>

#include <limits.h>

bool signova_first_difference_i32(const int32_t *samples, size_t sample_count,
                             int32_t *differences,
                             size_t difference_capacity)
{
    size_t i;

    if (sample_count < 2u) return true;
    if (samples == NULL || differences == NULL ||
        difference_capacity < sample_count - 1u) return false;

    for (i = 0u; i < sample_count - 1u; ++i) {
        int64_t difference = (int64_t)samples[i + 1u] - samples[i];
        if (difference < INT32_MIN || difference > INT32_MAX) return false;
    }

    for (i = 0u; i < sample_count - 1u; ++i) {
        differences[i] = (int32_t)((int64_t)samples[i + 1u] - samples[i]);
    }
    return true;
}
