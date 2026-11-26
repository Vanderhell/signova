#ifndef SIGNOVA_SIGNOVA_NCO_FREQUENCY_WORD_U32_H
#define SIGNOVA_SIGNOVA_NCO_FREQUENCY_WORD_U32_H

#ifdef __cplusplus
extern "C" {
#endif

/* Convert a frequency below a nonzero sample rate to a Q0.32 phase increment using nearest-even rounding. The output word wraps to zero when rounding reaches one full turn. */
#ifndef SIGNOVA_COLLECTION2_NCO_FREQUENCY_WORD_U32_H
#define SIGNOVA_COLLECTION2_NCO_FREQUENCY_WORD_U32_H
#include <stdbool.h>
#include <stdint.h>
bool signova_nco_frequency_word_u32(uint32_t frequency_hz,uint32_t sample_rate_hz,uint32_t *word);
#endif

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_NCO_FREQUENCY_WORD_U32_H */
