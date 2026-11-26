#ifndef RM_ENCODER_QUADRATURE_DELTA_I32_H
#define RM_ENCODER_QUADRATURE_DELTA_I32_H
#include <stdbool.h>
#include <stdint.h>
/* State encoding A=bit1, B=bit0; positive cycle 00->01->11->10->00.
 * Same state returns 0; adjacent Gray transitions return +/-1.
 * Two-bit transitions and states outside 0..3 fail without changing *delta. */
bool pc_encoder_quadrature_delta_i32(uint32_t previous_state,
                                     uint32_t current_state, int32_t *delta);
#endif
