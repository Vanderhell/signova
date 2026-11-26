#ifndef RM_SEQ_WINDOW_CONTAINS_U16_H
#define RM_SEQ_WINDOW_CONTAINS_U16_H
#include <stdbool.h>
#include <stdint.h>

/* Test membership in a half-open uint16 serial window shorter than half-range. */
bool pc_seq_window_contains_u16(uint16_t start, uint16_t index,
                                uint16_t length, bool *contains);
#endif
