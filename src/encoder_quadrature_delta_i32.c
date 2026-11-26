#include <signova/signova_encoder_quadrature_delta_i32.h>
#include <stddef.h>

bool signova_encoder_quadrature_delta_i32(uint32_t previous_state,
                                     uint32_t current_state, int32_t *delta)
{
    static const int8_t transition[16] = {
         0, 1,-1, 2,
        -1, 0, 2, 1,
         1, 2, 0,-1,
         2,-1, 1, 0
    };
    int8_t result;
    if (delta == NULL || previous_state > 3u || current_state > 3u)
        return false;
    result = transition[(previous_state << 2) | current_state];
    if (result == 2) return false;
    *delta = result;
    return true;
}
