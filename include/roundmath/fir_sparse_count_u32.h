#ifndef RM_FIR_SPARSE_COUNT_U32_H
#define RM_FIR_SPARSE_COUNT_U32_H

#include <stdbool.h>
#include <stdint.h>

bool pc_fir_sparse_count_u32(const int32_t *coefficients, uint32_t count,
                             uint32_t *nonzero_count);

#endif
