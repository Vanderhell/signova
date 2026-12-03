#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <signova/signova_first_difference_i32.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *state = x;
    return x;
}

int main(void)
{
    const int32_t samples[] = {INT32_MIN, -1, 0, INT32_MAX};
    int32_t out[3] = {77, 77, 77};
    uint32_t seed = UINT32_C(0x1221c0de), iteration;
    CHECK(signova_first_difference_i32(samples, 4u, out, 3u));
    CHECK(out[0] == INT32_MAX && out[1] == 1 && out[2] == INT32_MAX);
    CHECK(!signova_first_difference_i32(samples, 4u, out, 2u));
    CHECK(out[0] == INT32_MAX && out[1] == 1 && out[2] == INT32_MAX);
    {
        const int32_t bad[] = {INT32_MAX, INT32_MIN, 0};
        int32_t sentinel[] = {9, 8};
        CHECK(!signova_first_difference_i32(bad, 3u, sentinel, 2u));
        CHECK(sentinel[0] == 9 && sentinel[1] == 8);
    }
    CHECK(signova_first_difference_i32(NULL, 0u, NULL, 0u));
    CHECK(signova_first_difference_i32(NULL, 1u, NULL, 0u));
    CHECK(!signova_first_difference_i32(NULL, 2u, out, 3u));
    CHECK(!signova_first_difference_i32(samples, 2u, NULL, 1u));
    CHECK(signova_first_difference_i32(samples, 2u, out, 1u));
    CHECK(out[0] == INT32_MAX);
    for (iteration = 0u; iteration < 100000u; ++iteration) {
        int32_t block[8], difference[7];
        size_t count = (size_t)(next_u32(&seed) % 7u) + 2u;
        size_t i;
        int64_t total = 0;
        for (i = 0u; i < count; ++i)
            block[i] = (int32_t)(next_u32(&seed) % UINT32_C(2000000001)) - INT32_C(1000000000);
        CHECK(signova_first_difference_i32(block, count, difference, count - 1u));
        for (i = 0u; i + 1u < count; ++i) {
            int64_t expected = (int64_t)block[i + 1u] - (int64_t)block[i];
            CHECK(expected >= INT32_MIN && expected <= INT32_MAX);
            CHECK(difference[i] == (int32_t)expected);
            total += difference[i];
        }
        CHECK(total == (int64_t)block[count - 1u] - (int64_t)block[0]);
    }
    return 0;
}
