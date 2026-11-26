#include <stdbool.h>
#include <stdint.h>

bool signova_seq_window_contains_u8(uint8_t start, uint8_t index,
                               uint8_t length, bool *contains)
{
    if (contains == 0 || length >= UINT8_C(0x80)) return false;
    uint8_t distance=(uint8_t)(index-start);
    *contains=distance<length;
    return true;
}
