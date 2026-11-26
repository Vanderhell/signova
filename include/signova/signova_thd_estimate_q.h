#ifndef SIGNOVA_SIGNOVA_THD_ESTIMATE_Q_H
#define SIGNOVA_SIGNOVA_THD_ESTIMATE_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_experiment_thd_estimate_q(const uint16_t *powers, uint32_t count, uint32_t *thd_q16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_THD_ESTIMATE_Q_H */
