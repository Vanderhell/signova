#include <signova/signova_window_bartlett_q.h>

#include <assert.h>
#include <stdint.h>

int main(void)
{
    int32_t out = INT32_C(0x12345678);

    assert(!signova_window_bartlett_q(0u, 0u, 0u, &out));
    assert(out == INT32_C(0x12345678));
    assert(!signova_window_bartlett_q(2u, 2u, 0u, &out));
    assert(out == INT32_C(0x12345678));
    assert(!signova_window_bartlett_q(0u, 1u, 31u, &out));
    assert(out == INT32_C(0x12345678));
    assert(!signova_window_bartlett_q(0u, 1u, 0u, 0));
    assert(signova_window_bartlett_q(0u, 1u, 30u, &out));
    assert(out == 0);
    return 0;
}
