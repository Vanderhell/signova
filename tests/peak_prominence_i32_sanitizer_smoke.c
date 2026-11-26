#include <signova/signova_peak_prominence_i32.h>

#include <limits.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    const int32_t signal[] = {INT32_MIN, -3, 0, INT32_MAX, 0, -3, INT32_MIN};
    uint32_t out = 0u;
    size_t i, radius;

    if (!signova_peak_prominence_i32(signal, 7u, 3u, SIZE_MAX, &out) ||
        out != UINT32_MAX) return 1;
    if (!signova_peak_prominence_i32(signal, 7u, 3u, 1u, &out) ||
        out != (uint32_t)((int64_t)INT32_MAX)) return 2;

    for (i = 0u; i < 100000u; ++i) {
        const size_t peak = 1u + (i % 5u);
        radius = (i & 15u) == 0u ? SIZE_MAX : (i % 8u) + 1u;
        (void)signova_peak_prominence_i32(signal, 7u, peak, radius, &out);
    }
    out = 123u;
    if (signova_peak_prominence_i32(NULL, 7u, 3u, 1u, &out) || out != 123u) return 3;
    if (signova_peak_prominence_i32(signal, 7u, 3u, 1u, NULL)) return 4;
    return 0;
}
