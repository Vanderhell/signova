#include <signova/signova_iir_nyquist_gain_q.h>

#include <assert.h>
#include <limits.h>

int main(void)
{
    int32_t gain = 0;
    assert(signova_iir_nyquist_gain_q(64, 0, 0, 0, 0, 6u, &gain) && gain == 64);
    assert(signova_iir_nyquist_gain_q(32, -64, 32, 0, 0, 6u, &gain) && gain == 128);
    assert(signova_iir_nyquist_gain_q(32, -64, 32, 16, 0, 6u, &gain) && gain == 171);
    assert(signova_iir_nyquist_gain_q(5, 0, 0, -2, 0, 1u, &gain) && gain == 2);
    assert(signova_iir_nyquist_gain_q(7, 0, 0, -2, 0, 1u, &gain) && gain == 4);
    assert(signova_iir_nyquist_gain_q(-5, 0, 0, -2, 0, 1u, &gain) && gain == -2);
    assert(signova_iir_nyquist_gain_q(1, 0, 0, 0, 0, 31u, &gain) && gain == 1);
    gain = 123;
    assert(!signova_iir_nyquist_gain_q(INT32_MIN, INT32_MAX, INT32_MIN,
                                  0, 0, 0u, &gain));
    assert(gain == 123);
    assert(!signova_iir_nyquist_gain_q(1, 0, 0, INT32_MAX, 0, 31u, &gain));
    assert(gain == 123);
    assert(!signova_iir_nyquist_gain_q(1, 0, 0, 64, 0, 6u, &gain));
    assert(gain == 123);
    assert(!signova_iir_nyquist_gain_q(0, 0, 0, 0, 0, 32u, &gain));
    assert(gain == 123);
    assert(!signova_iir_nyquist_gain_q(0, 0, 0, 0, 0, 0u, 0));
    return 0;
}
