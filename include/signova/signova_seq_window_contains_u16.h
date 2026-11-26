#ifndef SIGNOVA_SIGNOVA_SEQ_WINDOW_CONTAINS_U16_H
#define SIGNOVA_SIGNOVA_SEQ_WINDOW_CONTAINS_U16_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

/* Test membership in a half-open uint16 serial window shorter than half-range. */
bool signova_seq_window_contains_u16(uint16_t start, uint16_t index,
                                uint16_t length, bool *contains);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SEQ_WINDOW_CONTAINS_U16_H */
