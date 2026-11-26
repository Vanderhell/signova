#include <signova/signova_chirp_linear_step_q.h>
#include <stddef.h>

bool signova_experiment_chirp_linear_step_q(uint32_t *phase_q0_32,
                                       uint32_t *tuning_word_q0_32,
                                       int32_t slope_word_per_sample)
{
    uint32_t phase, tuning;
    if (phase_q0_32 == NULL || tuning_word_q0_32 == NULL ||
        phase_q0_32 == tuning_word_q0_32) return false;
    phase = *phase_q0_32;
    tuning = *tuning_word_q0_32;
    *phase_q0_32 = phase + tuning;
    *tuning_word_q0_32 = tuning + (uint32_t)slope_word_per_sample;
    return true;
}
