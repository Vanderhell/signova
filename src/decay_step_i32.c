#include <signova/signova_decay_step_i32.h>

int32_t signova_decay_step_i32(int32_t value, uint32_t decay_per_update)
{
    const uint64_t magnitude = value < 0
                                   ? (uint64_t)(-(int64_t)value)
                                   : (uint64_t)value;
    uint64_t remaining;
    if ((uint64_t)decay_per_update >= magnitude) return 0;
    remaining = magnitude - decay_per_update;
    if (value < 0) return (int32_t)(-(int64_t)remaining);
    return (int32_t)remaining;
}
