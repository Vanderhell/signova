#ifndef SIGNOVA_SIGNOVA_DEBOUNCE_EDGE_LOCKOUT_H
#define SIGNOVA_SIGNOVA_DEBOUNCE_EDGE_LOCKOUT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
typedef struct { uint32_t edge_time; uint8_t initialized; } signova_debounce_edge_lockout_state;
/* First differing sample is accepted immediately; later edges are locked out. */
bool signova_debounce_edge_lockout(signova_debounce_edge_lockout_state *state,
                              uint32_t now, uint32_t lockout,
                              bool sample, bool *stable);

#ifdef __cplusplus
}
#endif

#endif /* SIGNOVA_SIGNOVA_DEBOUNCE_EDGE_LOCKOUT_H */
