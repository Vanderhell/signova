#include <signova/signova_fir_sparse_count_u32.h>
#include <limits.h>
#include <stddef.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

int main(void)
{
    static const int32_t all_zero[] = {0, 0, 0};
    static const int32_t mixed[] = {INT32_MIN, 0, INT32_MAX, -1};
    static const int32_t nonzero[] = {1, -1, INT32_MIN};
    uint32_t result = 99u;
    CHECK(signova_fir_sparse_count_u32(all_zero, 3u, &result) && result == 0u);
    CHECK(signova_fir_sparse_count_u32(mixed, 4u, &result) && result == 3u);
    CHECK(signova_fir_sparse_count_u32(nonzero, 3u, &result) && result == 3u);
    result = 99u;
    CHECK(!signova_fir_sparse_count_u32(NULL, 1u, &result) && result == 99u);
    CHECK(!signova_fir_sparse_count_u32(mixed, 0u, &result) && result == 99u);
    CHECK(!signova_fir_sparse_count_u32(mixed, 4u, NULL));
    return 0;
}
