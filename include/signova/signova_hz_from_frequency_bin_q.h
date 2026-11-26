#ifndef SIGNOVA_SIGNOVA_HZ_FROM_FREQUENCY_BIN_Q_H
#define SIGNOVA_SIGNOVA_HZ_FROM_FREQUENCY_BIN_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_experiment_hz_from_frequency_bin_q(uint32_t bin,uint32_t sample_rate_hz,uint32_t transform_length,uint64_t *frequency_hz_q16);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_HZ_FROM_FREQUENCY_BIN_Q_H */
