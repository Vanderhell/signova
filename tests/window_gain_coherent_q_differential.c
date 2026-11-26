#include <signova/signova_window_gain_coherent_q.h>

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t count;
    int32_t values[64];

    while (scanf("%" SCNu32, &count) == 1) {
        uint32_t i;
        int32_t result = INT32_C(0x13579BDF);
        if (count == 0u || count > 64u) return 2;
        for (i = 0u; i < count; ++i) {
            if (scanf("%" SCNd32, &values[i]) != 1) return 3;
        }
        if (!signova_window_gain_coherent_q(values, count, &result)) return 4;
        printf("%" PRId32 "\n", result);
    }
    return 0;
}
