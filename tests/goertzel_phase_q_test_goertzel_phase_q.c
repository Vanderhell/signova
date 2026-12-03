#include <signova/signova_goertzel_phase_q.h>
#include <stddef.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void)
{
    int16_t x[4] = { 0, 1, 0, 0 };
    uint32_t p = 123u;

    CHECK(signova_goertzel_phase_q(x, 4u, 0, &p));
    CHECK(p == UINT32_C(0xc0000000));
    x[0] = 1;
    x[1] = 0;
    CHECK(signova_goertzel_phase_q(x, 4u, 0, &p));
    CHECK(p == 0u);

    /* Regression: Q15 truncation used to collapse this nonzero imaginary
       component to zero and reject a valid negative-quarter-turn result. */
    x[0] = -3;
    x[1] = 2;
    CHECK(signova_goertzel_phase_q(x, 2u, 32767, &p));
    CHECK(p == UINT32_C(0xc0000000));

    x[0] = 0;
    x[1] = 0;
    p = 123u;
    CHECK(!signova_goertzel_phase_q(x, 4u, 0, &p) && p == 123u);
    CHECK(!signova_goertzel_phase_q(NULL, 4u, 0, &p) && p == 123u);
    CHECK(!signova_goertzel_phase_q(x, 17u, 0, &p) && p == 123u);
    CHECK(!signova_goertzel_phase_q(x, 4u, 32769, &p) && p == 123u);
    CHECK(!signova_goertzel_phase_q(x, 4u, -32769, &p) && p == 123u);
    return 0;
}
