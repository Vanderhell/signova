#include <signova/signova_vibration_crest_q.h>
#include <limits.h>
#include <stddef.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)

int main(void)
{
    const int16_t flat[] = {1, -1, 1, -1};
    const int16_t impulse[] = {0, 0, 0, 10};
    const int16_t zero[] = {0, 0};
    const int16_t endpoint[] = {INT16_MIN};
    const int16_t sparse[64] = {INT16_MIN};
    uint32_t q = 123u;
    CHECK(signova_vibration_crest_q(flat, 4u, &q) && q == 65536u);
    CHECK(signova_vibration_crest_q(impulse, 4u, &q) && q == 131072u);
    CHECK(signova_vibration_crest_q(endpoint, 1u, &q) && q == 65536u);
    CHECK(signova_vibration_crest_q(sparse, 64u, &q) && q == 524288u);
    q = 123u;
    CHECK(!signova_vibration_crest_q(NULL, 1u, &q) && q == 123u);
    CHECK(!signova_vibration_crest_q(zero, 2u, &q) && q == 123u);
    CHECK(!signova_vibration_crest_q(flat, 0u, &q) && q == 123u);
    CHECK(!signova_vibration_crest_q(flat, 65u, &q) && q == 123u);
    CHECK(!signova_vibration_crest_q(flat, 4u, NULL));
    return 0;
}
