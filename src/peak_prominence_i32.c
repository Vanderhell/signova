#include <stddef.h>
#include <signova/signova_peak_prominence_i32.h>

bool signova_peak_prominence_i32(const int32_t *samples, size_t count,
                            size_t peak_index, size_t max_radius,
                            uint32_t *prominence)
{
    const int32_t peak = (samples != NULL && peak_index < count)
                             ? samples[peak_index] : 0;
    int32_t left_min, right_min;
    size_t index, steps;
    uint32_t result;

    if (samples == NULL || prominence == NULL || count < 3u ||
        peak_index == 0u || peak_index >= count - 1u || max_radius == 0u)
        return false;
    if (peak <= samples[peak_index - 1u] || peak <= samples[peak_index + 1u])
        return false;

    left_min = peak;
    index = peak_index;
    steps = 0u;
    while (steps < max_radius && index > 0u) {
        --index;
        ++steps;
        if (samples[index] > peak) break;
        if (samples[index] < left_min) left_min = samples[index];
    }

    right_min = peak;
    index = peak_index;
    steps = 0u;
    while (steps < max_radius && index < count - 1u) {
        ++index;
        ++steps;
        if (samples[index] > peak) break;
        if (samples[index] < right_min) right_min = samples[index];
    }

    result = (uint32_t)((int64_t)peak -
                        (int64_t)(left_min > right_min ? left_min : right_min));
    *prominence = result;
    return true;
}
