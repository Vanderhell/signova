#ifndef SIGNOVA_SIGNOVA_AC_FORM_FACTOR_Q_EXPERIMENT_H
#define SIGNOVA_SIGNOVA_AC_FORM_FACTOR_Q_EXPERIMENT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_ac_form_factor_q_experiment(const int16_t *samples, uint16_t count,
                                    uint32_t *out_q16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_AC_FORM_FACTOR_Q_EXPERIMENT_H */
