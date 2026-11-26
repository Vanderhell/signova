#include <signova/signova_dither_round_i32.h>
#include <limits.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    int32_t out = 77;
    CHECK(signova_dither_round_i32(1, 3, 0u, &out) && out == 3);
    CHECK(signova_dither_round_i32(1, 3, 1u, &out) && out == 0);
    CHECK(signova_dither_round_i32(-1, 3, 0u, &out) && out == 0);
    CHECK(signova_dither_round_i32(-1, 3, 2u, &out) && out == -3);
    CHECK(signova_dither_round_i32(-6, 3, 0u, &out) && out == -6);
    out = 77;
    CHECK(!signova_dither_round_i32(1, 3, 3u, &out) && out == 77);
    CHECK(!signova_dither_round_i32(1, 0, 0u, &out) && out == 77);
    CHECK(!signova_dither_round_i32(1, -2, 0u, &out) && out == 77);
    CHECK(!signova_dither_round_i32(1, 3, 0u, 0));
    CHECK(!signova_dither_round_i32(INT32_MAX, 2, 0u, &out));
    return 0;
}
