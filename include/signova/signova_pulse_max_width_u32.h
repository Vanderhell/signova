#ifndef SIGNOVA_SIGNOVA_PULSE_MAX_WIDTH_U32_H
#define SIGNOVA_SIGNOVA_PULSE_MAX_WIDTH_U32_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Maximum captured pulse width in ticks. Null/empty input fails atomically. */
bool signova_pulse_max_width_u32(const uint32_t *widths, size_t count,
                            uint32_t *maximum);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_PULSE_MAX_WIDTH_U32_H */
