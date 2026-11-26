#include <signova/signova_envelope_attack_release_q.h>
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t initialized, magnitude, attack, release, count, i;
    int32_t sample;
    signova_envelope_attack_release_q_state state;
    while (scanf("%u %" SCNu32 " %u %u %u", &initialized, &magnitude, &attack, &release, &count) == 5) {
        if (initialized > 1u) return 2;
        state.initialized = initialized != 0u;
        state.magnitude = magnitude;
        for (i = 0u; i < count; ++i) {
            if (scanf("%" SCNd32, &sample) != 1) return 3;
            if (!signova_envelope_attack_release_q(sample, attack, release, &state)) break;
        }
        if (i != count) printf("invalid:%u:%" PRIu32 "\n", state.initialized ? 1u : 0u, state.magnitude);
        else printf("ok:%u:%" PRIu32 "\n", state.initialized ? 1u : 0u, state.magnitude);
    }
    return 0;
}
