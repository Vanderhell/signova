#ifndef SIGNOVA_SIGNOVA_DFT_BIN_Q_H
#define SIGNOVA_SIGNOVA_DFT_BIN_Q_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
bool signova_experiment_dft_bin_q(const int16_t *samples, const int32_t *cos_q15, const int32_t *sin_q15, uint32_t count, int64_t *real_q30, int64_t *imag_q30);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_DFT_BIN_Q_H */
