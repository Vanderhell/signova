#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include "../include/pc_seq_window_contains_u8.h"

int main(void)
{
    uint32_t sequence;
    uint32_t index;
    uint32_t count;

    for (sequence = 0u; sequence < 256u; ++sequence) {
        for (index = 0u; index < 256u; ++index) {
            for (count = 0u; count < 256u; ++count) {
                bool out = true;
                bool ok = pc_seq_window_contains_u8((uint8_t)sequence,
                                                    (uint8_t)index,
                                                    (uint8_t)count, &out);
                if (count >= 128u) {
                    assert(!ok && out);
                } else {
                    assert(ok && out == ((uint8_t)(index - sequence) < count));
                }
            }
        }
    }
    return 0;
}
