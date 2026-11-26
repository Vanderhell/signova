#include <signova/signova_spectral_rolloff_q.h>
#include <stdio.h>

int main(void)
{
    uint32_t values[256], count, threshold, i, result;
    while (scanf("%u %u", &count, &threshold) == 2) {
        if (count == 0u || count > 256u) return 2;
        for (i = 0u; i < count; ++i) if (scanf("%u", &values[i]) != 1) return 3;
        if (!signova_experiment_spectral_rolloff_q(values, count, threshold, &result)) return 4;
        printf("%u\n", result);
    }
    return 0;
}
