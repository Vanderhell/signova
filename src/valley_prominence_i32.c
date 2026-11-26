#include <stddef.h>
#include <signova/signova_valley_prominence_i32.h>

bool signova_valley_prominence_i32(const int32_t *samples, size_t count,
                              size_t valley_index, size_t max_radius,
                              uint32_t *prominence)
{
    const int32_t valley = (samples != NULL && valley_index < count)
                               ? samples[valley_index] : 0;
    int32_t left_max, right_max;
    size_t index, steps;
    uint32_t result;

    if (samples == NULL || prominence == NULL || count < 3u ||
        valley_index == 0u || valley_index >= count - 1u || max_radius == 0u)
        return false;
    if (valley >= samples[valley_index - 1u] ||
        valley >= samples[valley_index + 1u]) return false;

    left_max = valley;
    index = valley_index;
    steps = 0u;
    while (steps < max_radius && index > 0u) {
        --index;
        ++steps;
        if (samples[index] < valley) break;
        if (samples[index] > left_max) left_max = samples[index];
    }

    right_max = valley;
    index = valley_index;
    steps = 0u;
    while (steps < max_radius && index < count - 1u) {
        ++index;
        ++steps;
        if (samples[index] < valley) break;
        if (samples[index] > right_max) right_max = samples[index];
    }

    result = (uint32_t)((int64_t)(left_max < right_max ? left_max : right_max) -
                        (int64_t)valley);
    *prominence = result;
    return true;
}
