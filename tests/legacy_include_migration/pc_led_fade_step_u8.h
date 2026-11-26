#ifndef RM_LED_FADE_STEP_U8_H
#define RM_LED_FADE_STEP_U8_H
#include <stdint.h>
/* Move current toward target by at most step per call; never overshoot. */
uint8_t pc_led_fade_step_u8(uint8_t current, uint8_t target, uint8_t step);
#endif
