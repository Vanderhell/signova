#include <signova/signova_thd_estimate_q.h>
#include <stdio.h>
#ifdef ESP_PLATFORM
int main(void)
{
    const uint16_t powers[4] = {1000u, 100u, 0u, 0u};
    uint32_t result = UINT32_MAX;
    if (!signova_thd_estimate_q(powers, 4u, &result)) return 1;
    return result < UINT32_C(65536) ? 0 : 2;
}
#else
int main(void)
{
    uint16_t powers[16];
    uint32_t count, i, out;
    while (scanf("%u", &count) == 1) {
        if (count == 0u || count > 16u) return 2;
        for (i = 0u; i < count; ++i) if (scanf("%hu", &powers[i]) != 1) return 3;
        if (!signova_thd_estimate_q(powers, count, &out)) return 4;
        printf("%u\n", out);
    }
    return 0;
}
#endif
