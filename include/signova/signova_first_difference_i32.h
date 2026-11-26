#ifndef SIGNOVA_SIGNOVA_FIRST_DIFFERENCE_I32_H
#define SIGNOVA_SIGNOVA_FIRST_DIFFERENCE_I32_H

#ifdef __cplusplus
extern "C" {
#endif

/* Compute adjacent signed differences `samples[i+1] - samples[i]`. Requires capacity for `sample_count - 1` outputs; invalid input or an unrepresentable difference fails before writing output. For fewer than two samples, succeeds without reading or writing buffers. */
#ifndef SIGNOVA_COLLECTION2_FIRST_DIFFERENCE_I32_H
#define SIGNOVA_COLLECTION2_FIRST_DIFFERENCE_I32_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
bool signova_first_difference_i32(const int32_t *samples, size_t sample_count,
                             int32_t *differences,
                             size_t difference_capacity);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_FIRST_DIFFERENCE_I32_H */
