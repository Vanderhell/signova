#ifndef RM_PULSE_MAX_WIDTH_U32_H
#define RM_PULSE_MAX_WIDTH_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Maximum captured pulse width in ticks. Null/empty input fails atomically. */
bool pc_pulse_max_width_u32(const uint32_t *widths, size_t count,
                            uint32_t *maximum);
#endif
