#include <signova/signova_window_bartlett_q.h>

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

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
