#include <signova/signova_iir_dc_gain_q.h>

#include <assert.h>
#include <limits.h>

int main(void)
{
    int32_t gain = 0;
    assert(signova_iir_dc_gain_q(64, 0, 0, 0, 0, 6u, &gain) && gain == 64);
    assert(signova_iir_dc_gain_q(64, 0, 0, -16, 0, 6u, &gain) && gain == 85);
    assert(signova_iir_dc_gain_q(5, 0, 0, 2, 0, 1u, &gain) && gain == 2);
    assert(signova_iir_dc_gain_q(7, 0, 0, 2, 0, 1u, &gain) && gain == 4);
    assert(signova_iir_dc_gain_q(-5, 0, 0, 2, 0, 1u, &gain) && gain == -2);
    assert(signova_iir_dc_gain_q(1, 0, 0, 0, 0, 31u, &gain) && gain == 1);
    assert(signova_iir_dc_gain_q(INT32_MAX, 0, 0, 0, 0, 31u, &gain) && gain == INT32_MAX);
    assert(signova_iir_dc_gain_q(INT32_MIN, 0, 0, 0, 0, 0u, &gain) && gain == INT32_MIN);
    gain = 123;
    assert(!signova_iir_dc_gain_q(1, 0, 0, INT32_MIN + 1, 0, 31u, &gain));
    assert(gain == 123); /* positive 2^31 cannot fit */
    assert(signova_iir_dc_gain_q(-1, 0, 0, INT32_MIN + 1, 0, 31u, &gain));
    assert(gain == INT32_MIN);
    assert(!signova_iir_dc_gain_q(1, 0, 0, -64, 0, 6u, &gain));
    assert(gain == INT32_MIN); /* singular failure is transactional */
    assert(!signova_iir_dc_gain_q(0, 0, 0, 0, 0, 32u, &gain));
    assert(gain == INT32_MIN);
    assert(!signova_iir_dc_gain_q(0, 0, 0, 0, 0, 0u, 0));
    return 0;
}
