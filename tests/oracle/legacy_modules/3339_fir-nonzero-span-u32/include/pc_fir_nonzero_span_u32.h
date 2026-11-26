#ifndef RM_FIR_NONZERO_SPAN_U32_H
#define RM_FIR_NONZERO_SPAN_U32_H

#include <stdbool.h>
#include <stdint.h>

bool pc_fir_nonzero_span_u32(const int32_t *coefficients, uint32_t count,
                             uint32_t *start, uint32_t *span_length);

#endif
