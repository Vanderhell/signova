#ifndef SIGNOVA_SIGNOVA_FIR_SPARSE_COUNT_U32_H
#define SIGNOVA_SIGNOVA_FIR_SPARSE_COUNT_U32_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdbool.h>
#include <stdint.h>

bool signova_fir_sparse_count_u32(const int32_t *coefficients, uint32_t count,
                             uint32_t *nonzero_count);


#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FIR_SPARSE_COUNT_U32_H */
