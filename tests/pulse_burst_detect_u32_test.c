#include <signova/signova_pulse_burst_detect_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
int main(void) {
    signova_pulse_burst_state s={0u,0u,0u}; bool b=true;
    assert(signova_pulse_burst_detect_u32(&s,100u,10u,3u,&b) && !b && s.pulse_count==1u);
    assert(signova_pulse_burst_detect_u32(&s,105u,10u,3u,&b) && !b && s.pulse_count==2u);
    assert(signova_pulse_burst_detect_u32(&s,109u,10u,3u,&b) && b && s.pulse_count==3u);
    assert(signova_pulse_burst_detect_u32(&s,110u,10u,3u,&b) && !b && s.pulse_count==1u);
    assert(signova_pulse_burst_detect_u32(&s,UINT32_MAX-2u,10u,2u,&b) && !b);
    assert(signova_pulse_burst_detect_u32(&s,1u,10u,2u,&b) && b);
    s.window_start=10u; s.pulse_count=UINT32_MAX-1u; s.initialized=1u;
    assert(signova_pulse_burst_detect_u32(&s,11u,10u,UINT32_MAX,&b) && b && s.pulse_count==UINT32_MAX);
    assert(signova_pulse_burst_detect_u32(&s,12u,10u,UINT32_MAX,&b) && b && s.pulse_count==UINT32_MAX);
    s.window_start=0u; s.pulse_count=0u; s.initialized=0u;
    assert(signova_pulse_burst_detect_u32(&s,0u,UINT32_MAX/2u,2u,&b) && !b);
    assert(signova_pulse_burst_detect_u32(&s,UINT32_MAX/2u-1u,UINT32_MAX/2u,2u,&b) && b);
    assert(signova_pulse_burst_detect_u32(&s,UINT32_MAX/2u,UINT32_MAX/2u,2u,&b) && !b && s.pulse_count==1u);
    s.initialized=1u; s.pulse_count=0u;
    assert(!signova_pulse_burst_detect_u32(&s,1u,10u,2u,&b));
    s.pulse_count=1u;
    { signova_pulse_burst_state bad={0u,0u,2u}, old=bad; bool prev=b;
      assert(!signova_pulse_burst_detect_u32(&bad,1u,10u,2u,&b));
      assert(bad.initialized==old.initialized && b==prev); }
    assert(!signova_pulse_burst_detect_u32(&s,0u,0u,2u,&b));
    assert(!signova_pulse_burst_detect_u32(&s,0u,10u,1u,&b));
    assert(!signova_pulse_burst_detect_u32(&s,0u,UINT32_C(0x80000000),2u,&b));
    assert(!signova_pulse_burst_detect_u32(&s,0u,10u,2u,NULL));
    return 0;
}
