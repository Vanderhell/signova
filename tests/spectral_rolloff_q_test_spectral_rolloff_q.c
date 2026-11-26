#include <signova/signova_spectral_rolloff_q.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>

int main(void)
{
    uint32_t out = 99u, i;
    uint32_t a[] = {1u, 1u, 1u, 1u};
    uint32_t b[] = {0u, 0u, 7u, 0u, 3u};
    uint32_t z[] = {0u, 0u};
    uint32_t maxv[256];
    assert(signova_experiment_spectral_rolloff_q(a, 4u, 0u, &out) && out == 0u);
    assert(signova_experiment_spectral_rolloff_q(a, 4u, 16384u, &out) && out == 0u);
    assert(signova_experiment_spectral_rolloff_q(a, 4u, 16385u, &out) && out == 1u);
    assert(signova_experiment_spectral_rolloff_q(a, 4u, 65536u, &out) && out == 3u);
    assert(signova_experiment_spectral_rolloff_q(b, 5u, 65536u, &out) && out == 4u);
    assert(signova_experiment_spectral_rolloff_q(b, 5u, 32768u, &out) && out == 2u);
    for (i = 0u; i < 256u; ++i) maxv[i] = UINT32_MAX;
    assert(signova_experiment_spectral_rolloff_q(maxv, 256u, 65536u, &out) && out == 255u);
    out = 123u;
    assert(!signova_experiment_spectral_rolloff_q(z, 2u, 1u, &out) && out == 123u);
    assert(!signova_experiment_spectral_rolloff_q(a, 0u, 1u, &out) && out == 123u);
    assert(!signova_experiment_spectral_rolloff_q(a, 257u, 1u, &out) && out == 123u);
    assert(!signova_experiment_spectral_rolloff_q(a, 4u, 65537u, &out) && out == 123u);
    assert(!signova_experiment_spectral_rolloff_q(NULL, 4u, 1u, &out) && out == 123u);
    assert(!signova_experiment_spectral_rolloff_q(a, 4u, 1u, NULL));
    return 0;
}
