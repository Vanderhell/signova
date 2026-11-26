/* Provisional declaration generated from candidate source; review before release. */
#ifndef PC_COLLECTION2_FIRST_DIFFERENCE_I32_H
#define PC_COLLECTION2_FIRST_DIFFERENCE_I32_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
bool pc_first_difference_i32(const int32_t *samples, size_t sample_count,
                             int32_t *differences,
                             size_t difference_capacity);
#endif
