#ifndef RM_AC_FORM_FACTOR_Q_EXPERIMENT_H
#define RM_AC_FORM_FACTOR_Q_EXPERIMENT_H
#include <stdbool.h>
#include <stdint.h>
bool pc_ac_form_factor_q_experiment(const int16_t *samples, uint16_t count,
                                    uint32_t *out_q16);
#endif
