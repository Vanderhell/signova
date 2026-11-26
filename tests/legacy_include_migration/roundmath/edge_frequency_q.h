#ifndef RM_EDGE_FREQUENCY_Q_H
#define RM_EDGE_FREQUENCY_Q_H
#include <stdbool.h>
#include <stdint.h>
/* Convert timer_hz/period_ticks to unsigned Q16 Hz, nearest ties to even. */
bool pc_edge_frequency_q(uint32_t timer_hz, uint32_t period_ticks,
                         uint32_t *frequency_q16);
#endif
