#ifndef SIGNOVA_SIGNOVA_LED_FADE_STEP_U8_H
#define SIGNOVA_SIGNOVA_LED_FADE_STEP_U8_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
/* Move current toward target by at most step per call; never overshoot. */
uint8_t signova_led_fade_step_u8(uint8_t current, uint8_t target, uint8_t step);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_LED_FADE_STEP_U8_H */
