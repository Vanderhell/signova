#include <signova/signova_spectral_rolloff_q.h>
#include <stddef.h>

bool signova_experiment_spectral_rolloff_q(const uint32_t *weights, uint32_t count, uint32_t threshold_q16, uint32_t *rolloff_bin)
{
    uint64_t total = 0u, cumulative = 0u, target;
    uint32_t i;
    if (weights == NULL || rolloff_bin == NULL || count == 0u || count > 256u || threshold_q16 > 65536u) return false;
    for (i = 0u; i < count; ++i) total += weights[i];
    if (total == 0u) return false;
    target = total * threshold_q16;
    for (i = 0u; i < count; ++i) {
        cumulative += weights[i];
        if (cumulative * UINT64_C(65536) >= target) {
            *rolloff_bin = i;
            return true;
        }
    }
    return false;
}
