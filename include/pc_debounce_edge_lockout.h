#ifndef RM_DEBOUNCE_EDGE_LOCKOUT_H
#define RM_DEBOUNCE_EDGE_LOCKOUT_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t edge_time; uint8_t initialized; } pc_debounce_edge_lockout_state;
/* First differing sample is accepted immediately; later edges are locked out. */
bool pc_debounce_edge_lockout(pc_debounce_edge_lockout_state *state,
                              uint32_t now, uint32_t lockout,
                              bool sample, bool *stable);
#endif
