#include <signova/signova_spectral_rolloff_q.h>
#include <stdio.h>
#ifdef ESP_PLATFORM
int main(void)
{
    const uint32_t values[4] = {1u, 2u, 3u, 4u};
    uint32_t result = UINT32_MAX;
    if (!signova_spectral_rolloff_q(values, 4u, UINT32_C(32768), &result)) return 1;
    return result < 4u ? 0 : 2;
}
#else
int main(void)
{
    uint32_t values[256], count, threshold, i, result;
    while (scanf("%u %u", &count, &threshold) == 2) {
        if (count == 0u || count > 256u) return 2;
        for (i = 0u; i < count; ++i) if (scanf("%u", &values[i]) != 1) return 3;
        if (!signova_spectral_rolloff_q(values, count, threshold, &result)) return 4;
        printf("%u\n", result);
    }
    return 0;
}
#endif
