#ifndef RM_EXPERIMENT_DFT_BIN_Q_H
#define RM_EXPERIMENT_DFT_BIN_Q_H
#include <stdbool.h>
#include <stdint.h>
bool pc_experiment_dft_bin_q(const int16_t *samples, const int32_t *cos_q15, const int32_t *sin_q15, uint32_t count, int64_t *real_q30, int64_t *imag_q30);
#endif
