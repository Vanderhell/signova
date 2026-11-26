#ifndef RM_DDS_FREQ_TO_STEP_U32_H
#define RM_DDS_FREQ_TO_STEP_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Convert frequency/sample_rate to a Q0.32 turns-per-sample increment.
 * Accept 0 <= frequency_hz <= sample_rate_hz/2 (Nyquist inclusive).
 * Round the exact ratio*2^32 to nearest, ties to even. Invalid inputs leave
 * *step unchanged. */
bool pc_dds_freq_to_step_u32(uint32_t frequency_hz, uint32_t sample_rate_hz,
                             uint32_t *step);
#endif
