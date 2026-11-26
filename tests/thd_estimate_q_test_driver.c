#include <signova/signova_thd_estimate_q.h>
#include <stdio.h>

int main(void)
{
    uint16_t p[16];
    uint32_t count, i, out;
    while (scanf("%u", &count) == 1) {
        if (count == 0u || count > 16u) return 2;
        for (i = 0u; i < count; ++i) if (scanf("%hu", &p[i]) != 1) return 3;
        if (!signova_experiment_thd_estimate_q(p, count, &out)) return 4;
        printf("%u\n", out);
    }
    return 0;
}
