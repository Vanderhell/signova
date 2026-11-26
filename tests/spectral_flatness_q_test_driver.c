#include <signova/signova_spectral_flatness_q.h>
#include <stdio.h>

int main(void)
{
    uint32_t values[64], count, i, result;
    while (scanf("%u", &count) == 1) {
        if (count == 0u || count > 64u) return 2;
        for (i = 0u; i < count; ++i) if (scanf("%u", &values[i]) != 1) return 3;
        if (!signova_experiment_spectral_flatness_q(values, count, &result)) return 4;
        printf("%u\n", result);
    }
    return 0;
}
