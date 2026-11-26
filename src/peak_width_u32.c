#include <stddef.h>
#include <signova/signova_peak_width_u32.h>

static uint32_t signova_fraction_q16_nearest_even(int64_t numerator,
                                              int64_t denominator)
{
    const int64_t scaled = numerator * INT64_C(65536);
    int64_t quotient = scaled / denominator;
    const int64_t remainder = scaled % denominator;
    const int64_t twice_remainder = remainder * 2;
    if (twice_remainder > denominator ||
        (twice_remainder == denominator && (quotient & 1) != 0))
        ++quotient;
    return (uint32_t)quotient;
}

bool signova_peak_width_u32(const int32_t *samples, size_t count,
                       size_t peak_index, size_t max_radius,
                       uint32_t *width_q16_16)
{
    const int32_t peak = (samples != NULL && peak_index < count)
                             ? samples[peak_index] : 0;
    int32_t left_min, right_min, contour;
    size_t left_base, right_base, index, steps;
    int64_t evaluation_twice;
    uint64_t left_position, right_position;
    uint32_t fraction;

    if (samples == NULL || width_q16_16 == NULL || count < 3u ||
        count > 65536u || peak_index == 0u || peak_index >= count - 1u ||
        max_radius == 0u) return false;
    if (peak <= samples[peak_index - 1u] || peak <= samples[peak_index + 1u])
        return false;

    left_min = peak;
    left_base = peak_index;
    index = peak_index;
    steps = 0u;
    while (steps < max_radius && index > 0u) {
        --index;
        ++steps;
        if (samples[index] > peak) break;
        if (samples[index] < left_min) {
            left_min = samples[index];
            left_base = index;
        }
    }

    right_min = peak;
    right_base = peak_index;
    index = peak_index;
    steps = 0u;
    while (steps < max_radius && index < count - 1u) {
        ++index;
        ++steps;
        if (samples[index] > peak) break;
        if (samples[index] < right_min) {
            right_min = samples[index];
            right_base = index;
        }
    }

    contour = left_min > right_min ? left_min : right_min;
    evaluation_twice = (int64_t)peak + (int64_t)contour;

    index = peak_index;
    while (index > left_base &&
           (int64_t)2 * (int64_t)samples[index] > evaluation_twice)
        --index;
    if ((int64_t)2 * (int64_t)samples[index] == evaluation_twice) {
        left_position = (uint64_t)index << 16;
    } else {
        const int64_t low = samples[index];
        const int64_t high = samples[index + 1u];
        fraction = signova_fraction_q16_nearest_even(
            evaluation_twice - 2 * low, 2 * (high - low));
        left_position = ((uint64_t)index << 16) + fraction;
    }

    index = peak_index;
    while (index < right_base &&
           (int64_t)2 * (int64_t)samples[index] > evaluation_twice)
        ++index;
    if ((int64_t)2 * (int64_t)samples[index] == evaluation_twice) {
        right_position = (uint64_t)index << 16;
    } else {
        const int64_t high = samples[index - 1u];
        const int64_t low = samples[index];
        fraction = signova_fraction_q16_nearest_even(
            2 * high - evaluation_twice, 2 * (high - low));
        right_position = ((uint64_t)(index - 1u) << 16) + fraction;
    }

    *width_q16_16 = (uint32_t)(right_position - left_position);
    return true;
}
