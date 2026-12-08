#include <signova/signova_spectral_flatness_q.h>
#include <stdio.h>
#include <stdint.h>

#ifndef ESP_PLATFORM
int main(void)
{
    uint32_t values[64], count, i, result;
    while (scanf("%u", &count) == 1) {
        if (count == 0u || count > 64u) return 2;
        for (i = 0u; i < count; ++i) if (scanf("%u", &values[i]) != 1) return 3;
        if (!signova_spectral_flatness_q(values, count, &result)) return 4;
        printf("%u\n", result);
    }
    return 0;
}

#endif
#ifdef ESP_PLATFORM
int main(void)
{
    const uint32_t values[4] = {1u, 2u, 3u, 4u};
    uint32_t result = UINT32_MAX;
    if (!signova_spectral_flatness_q(values, 4u, &result)) return 1;
    return result <= UINT32_C(65536) ? 0 : 2;
}
#endif
