#ifndef SIGNOVA_SIGNOVA_FIR_NONZERO_SPAN_U32_H
#define SIGNOVA_SIGNOVA_FIR_NONZERO_SPAN_U32_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

bool signova_fir_nonzero_span_u32(const int32_t *coefficients, uint32_t count,
                             uint32_t *start, uint32_t *span_length);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FIR_NONZERO_SPAN_U32_H */
