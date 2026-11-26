#include <signova/signova_spectral_flatness_q.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    uint32_t out = 99u;
    uint32_t a[] = {1u};
    uint32_t b[] = {7u, 7u, 7u};
    uint32_t c[] = {1u, 4u};
    uint32_t d[] = {0u, 9u};
    uint32_t z[] = {0u, 0u};
    uint32_t e[64];
    uint32_t i;
    for (i = 0u; i < 64u; ++i) e[i] = UINT32_MAX;
    assert(signova_experiment_spectral_flatness_q(a, 1u, &out) && out == 65536u);
    assert(signova_experiment_spectral_flatness_q(b, 3u, &out) && out == 65536u);
    assert(signova_experiment_spectral_flatness_q(c, 2u, &out));
    assert(out >= 52427u && out <= 52429u);
    assert(signova_experiment_spectral_flatness_q(d, 2u, &out) && out == 0u);
    out = 321u;
    assert(!signova_experiment_spectral_flatness_q(z, 2u, &out) && out == 321u);
    assert(signova_experiment_spectral_flatness_q(e, 64u, &out) && out == 65536u);
    out = 123u;
    assert(!signova_experiment_spectral_flatness_q(NULL, 2u, &out) && out == 123u);
    assert(!signova_experiment_spectral_flatness_q(a, 0u, &out) && out == 123u);
    assert(!signova_experiment_spectral_flatness_q(a, 65u, &out) && out == 123u);
    assert(!signova_experiment_spectral_flatness_q(a, 1u, NULL));
    return 0;
}
