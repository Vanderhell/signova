#ifndef RM_SEQ_WINDOW_CONTAINS_U8_H
#define RM_SEQ_WINDOW_CONTAINS_U8_H
#include <stdbool.h>
#include <stdint.h>
bool pc_seq_window_contains_u8(uint8_t start, uint8_t index,
                               uint8_t length, bool *contains);
#endif
