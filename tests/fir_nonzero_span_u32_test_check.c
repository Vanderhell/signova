#include <signova/signova_fir_nonzero_span_u32.h>
#include <limits.h>
#include <stddef.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

int main(void)
{
    static const int32_t zero[] = {0, 0, 0};
    static const int32_t padded[] = {0, INT32_MIN, 0, INT32_MAX, 0};
    static const int32_t singleton[] = {INT32_MIN};
    uint32_t start = 77u, length = 88u;
    CHECK(signova_fir_nonzero_span_u32(zero, 3u, &start, &length) &&
          start == 0u && length == 0u);
    CHECK(signova_fir_nonzero_span_u32(padded, 5u, &start, &length) &&
          start == 1u && length == 3u);
    CHECK(signova_fir_nonzero_span_u32(singleton, 1u, &start, &length) &&
          start == 0u && length == 1u);
    start = 77u; length = 88u;
    CHECK(!signova_fir_nonzero_span_u32(NULL, 1u, &start, &length) &&
          start == 77u && length == 88u);
    CHECK(!signova_fir_nonzero_span_u32(padded, 0u, &start, &length) &&
          start == 77u && length == 88u);
    CHECK(!signova_fir_nonzero_span_u32(padded, 5u, NULL, &length) && length == 88u);
    CHECK(!signova_fir_nonzero_span_u32(padded, 5u, &start, NULL) && start == 77u);
    CHECK(!signova_fir_nonzero_span_u32(padded, 5u, &start, &start) && start == 77u);
    return 0;
}
