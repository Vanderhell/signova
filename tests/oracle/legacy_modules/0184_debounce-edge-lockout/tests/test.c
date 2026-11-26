#include "../include/pc_debounce_edge_lockout.h"
#include <assert.h>
#include <stdint.h>
int main(void) {
    pc_debounce_edge_lockout_state s={0u,0u}; bool y=false;
    assert(pc_debounce_edge_lockout(&s,100u,5u,true,&y) && y);
    assert(pc_debounce_edge_lockout(&s,101u,5u,false,&y) && y);
    assert(pc_debounce_edge_lockout(&s,104u,5u,false,&y) && y);
    assert(pc_debounce_edge_lockout(&s,105u,5u,false,&y) && !y);
    assert(pc_debounce_edge_lockout(&s,UINT32_MAX-2u,5u,true,&y) && !y);
    assert(pc_debounce_edge_lockout(&s,2u,5u,true,&y) && y);
    assert(pc_debounce_edge_lockout(&s,3u,0u,false,&y) && !y);
    { pc_debounce_edge_lockout_state bad={0u,2u}, before=bad; bool old=y;
      assert(!pc_debounce_edge_lockout(&bad,0u,1u,true,&y));
      assert(bad.initialized==before.initialized && y==old); }
    assert(!pc_debounce_edge_lockout(&s,0u,UINT32_C(0x80000000),true,&y));
    return 0;
}
