#ifndef SIGNOVA_SIGNOVA_SIGNAL_DC_OFFSET_I32_H
#define SIGNOVA_SIGNOVA_SIGNAL_DC_OFFSET_I32_H

#ifdef __cplusplus
extern "C" {
#endif

/* Compute the arithmetic mean of signed 32-bit samples, rounded to nearest-even. The sum is accumulated in signed 64-bit arithmetic. */
#ifndef SIGNOVA_COLLECTION2_SIGNAL_DC_OFFSET_I32_H
#define SIGNOVA_COLLECTION2_SIGNAL_DC_OFFSET_I32_H
#include <stdbool.h>
#include <stdint.h>
bool signova_signal_dc_offset_i32(const int32_t *samples, uint32_t count, int32_t *offset);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_SIGNAL_DC_OFFSET_I32_H */
