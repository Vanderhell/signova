#ifndef SIGNOVA_SIGNOVA_PULSE_MIN_WIDTH_U32_H
#define SIGNOVA_SIGNOVA_PULSE_MIN_WIDTH_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Minimum captured pulse width in ticks. Null/empty input fails atomically. */
bool signova_pulse_min_width_u32(const uint32_t *widths, size_t count,
                            uint32_t *minimum);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_PULSE_MIN_WIDTH_U32_H */
