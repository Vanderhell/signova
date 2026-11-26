#include <signova/signova_thd_estimate_q.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    uint32_t out = 123u, i;
    uint16_t a[] = {4u};
    uint16_t b[] = {4u, 1u};
    uint16_t c[] = {1u, 16u};
    uint16_t d[16];
    uint16_t max_ratio[16] = {1u};
    assert(signova_experiment_thd_estimate_q(a, 1u, &out) && out == 0u);
    assert(signova_experiment_thd_estimate_q(b, 2u, &out) && out == 32768u);
    assert(signova_experiment_thd_estimate_q(c, 2u, &out) && out == 262144u);
    for (i = 0u; i < 16u; ++i) d[i] = UINT16_MAX;
    for (i = 1u; i < 16u; ++i) max_ratio[i] = UINT16_MAX;
    assert(signova_experiment_thd_estimate_q(d, 16u, &out));
    assert(out > 0u && out < UINT32_MAX);
    assert(signova_experiment_thd_estimate_q(max_ratio, 16u, &out));
    assert(out > 64000000u && out < 65000000u);
    out = 77u;
    assert(!signova_experiment_thd_estimate_q(NULL, 1u, &out) && out == 77u);
    assert(!signova_experiment_thd_estimate_q(a, 0u, &out) && out == 77u);
    assert(!signova_experiment_thd_estimate_q(d, 17u, &out) && out == 77u);
    assert(!signova_experiment_thd_estimate_q((uint16_t[]){0u}, 1u, &out) && out == 77u);
    assert(!signova_experiment_thd_estimate_q(a, 1u, NULL));
    return 0;
}
