#include <signova/signova_window_bartlett_q.h>
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#ifdef ESP_PLATFORM
int main(void)
{
    static const int32_t expected5[5] = {0, 128, 256, 128, 0};
    int32_t value;
    uint32_t i;
    for (i = 0u; i < 5u; ++i) {
        if (!signova_window_bartlett_q(i, 5u, 8u, &value) || value != expected5[i]) return 1;
    }
    if (!signova_window_bartlett_q(1u, 4u, 2u, &value) || value != 3) return 2;
    value = INT32_C(0x13579BDF);
    if (signova_window_bartlett_q(5u, 5u, 8u, &value) || value != INT32_C(0x13579BDF)) return 3;
    if (signova_window_bartlett_q(0u, 0u, 8u, &value) || value != INT32_C(0x13579BDF)) return 4;
    return 0;
}
#else
int main(int argc, char **argv)
{
    uint32_t index;
    uint32_t length;
    unsigned fractional_bits;
    (void)argv;
    if (argc != 1) return 2;
    while (scanf("%" SCNu32 " %" SCNu32 " %u", &index, &length,
                 &fractional_bits) == 3) {
        int32_t result = INT32_C(0x13579BDF);
        if (fractional_bits > UINT8_MAX ||
            !signova_window_bartlett_q(index, length, (uint8_t)fractional_bits,
                                  &result)) return 3;
        printf("%" PRId32 "\n", result);
    }
    return 0;
}
#endif
