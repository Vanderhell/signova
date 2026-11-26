#include <stdbool.h>
#include <stdint.h>

bool signova_seq_window_contains_u16(uint16_t start, uint16_t index,
                                uint16_t length, bool *contains)
{
    if (contains == 0 || length >= UINT16_C(0x8000)) {
        return false;
    }
    uint16_t distance = (uint16_t)(index - start);
    *contains = distance < length;
    return true;
}
