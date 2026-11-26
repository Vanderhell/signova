#include <stddef.h>
#include <signova/signova_pcm_peak_to_peak_i32.h>
#include <limits.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

int main(void)
{
    const int32_t one[] = {INT32_MIN};
    const int32_t mixed[] = {-9, 4, 0};
    const int32_t edges[] = {INT32_MIN, INT32_MAX};
    uint32_t span = 123u;
    CHECK(signova_pcm_peak_to_peak_i32(one, 1u, &span) && span == 0u);
    CHECK(signova_pcm_peak_to_peak_i32(mixed, 3u, &span) && span == 13u);
    CHECK(signova_pcm_peak_to_peak_i32(edges, 2u, &span) && span == UINT32_MAX);
    span = 123u;
    CHECK(!signova_pcm_peak_to_peak_i32(NULL, 1u, &span) && span == 123u);
    CHECK(!signova_pcm_peak_to_peak_i32(mixed, 0u, &span) && span == 123u);
    CHECK(!signova_pcm_peak_to_peak_i32(mixed, 3u, NULL));
    return 0;
}
