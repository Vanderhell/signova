#include <signova/signova_chirp_log_step_q.h>
#include <stddef.h>

bool signova_experiment_chirp_log_step_q(uint32_t *phase_q0_32,
                                    uint32_t *tuning_word_q0_32,
                                    uint32_t multiplier_q1_31)
{
    uint64_t product, quotient;
    uint32_t remainder, tuning;
    if (phase_q0_32 == NULL || tuning_word_q0_32 == NULL ||
        phase_q0_32 == tuning_word_q0_32) return false;
    tuning = *tuning_word_q0_32;
    product = (uint64_t)tuning * multiplier_q1_31;
    quotient = product >> 31;
    remainder = (uint32_t)(product & UINT64_C(0x7fffffff));
    if (remainder > UINT32_C(0x40000000) ||
        (remainder == UINT32_C(0x40000000) && (quotient & 1u) != 0u)) ++quotient;
    if (quotient > UINT32_MAX) return false;
    *phase_q0_32 += tuning;
    *tuning_word_q0_32 = (uint32_t)quotient;
    return true;
}
