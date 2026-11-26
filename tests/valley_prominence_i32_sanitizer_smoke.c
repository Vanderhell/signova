#include <signova/signova_valley_prominence_i32.h>

#include <limits.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    const int32_t signal[] = {INT32_MAX, 3, 0, INT32_MIN, 0, 3, INT32_MAX};
    uint32_t out = 0u;
    size_t i;

    if (!signova_valley_prominence_i32(signal, 7u, 3u, SIZE_MAX, &out) ||
        out != UINT32_MAX) return 1;
    for (i = 0u; i < 100000u; ++i)
        (void)signova_valley_prominence_i32(signal, 7u, 1u + (i % 5u),
                                       (i & 15u) == 0u ? SIZE_MAX : (i % 8u) + 1u,
                                       &out);
    out = 123u;
    if (signova_valley_prominence_i32(NULL, 7u, 3u, 1u, &out) || out != 123u) return 2;
    if (signova_valley_prominence_i32(signal, 7u, 3u, 1u, NULL)) return 3;
    return 0;
}
