#include <signova/signova_window_gain_coherent_q.h>

#include <assert.h>
#include <stdint.h>

int main(void)
{
    const int32_t one[] = { 1 };
    int32_t result = 12345;
    assert(!signova_window_gain_coherent_q(one, 0u, &result));
    assert(result == 12345);
    assert(!signova_window_gain_coherent_q(one, 1u, 0));
    assert(!signova_window_gain_coherent_q(0, 1u, &result));
    assert(result == 12345);
    return 0;
}
