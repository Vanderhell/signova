#include <signova/signova_led_fade_step_u8.h>

uint8_t signova_led_fade_step_u8(uint8_t current, uint8_t target, uint8_t step)
{
    uint16_t delta;
    if (current < target) {
        delta = (uint16_t)target - current;
        return delta <= step ? target : (uint8_t)(current + step);
    }
    if (current > target) {
        delta = (uint16_t)current - target;
        return delta <= step ? target : (uint8_t)(current - step);
    }
    return current;
}
