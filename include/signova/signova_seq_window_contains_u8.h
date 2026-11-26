#ifndef SIGNOVA_SIGNOVA_SEQ_WINDOW_CONTAINS_U8_H
#define SIGNOVA_SIGNOVA_SEQ_WINDOW_CONTAINS_U8_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_seq_window_contains_u8(uint8_t start, uint8_t index,
                               uint8_t length, bool *contains);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SEQ_WINDOW_CONTAINS_U8_H */
