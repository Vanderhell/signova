#include <signova/signova_pulse_train_count_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
int main(void) {
    signova_pulse_train_state s={0u,0u,0u}; uint32_t n=99u;
    assert(signova_pulse_train_count_u32(&s,100u,5u,&n) && n==1u);
    assert(signova_pulse_train_count_u32(&s,105u,5u,&n) && n==2u);
    assert(signova_pulse_train_count_u32(&s,110u,5u,&n) && n==3u);
    assert(signova_pulse_train_count_u32(&s,116u,5u,&n) && n==1u);
    assert(signova_pulse_train_count_u32(&s,UINT32_MAX-2u,5u,&n) && n==1u);
    assert(signova_pulse_train_count_u32(&s,1u,5u,&n) && n==2u);
    s.last_pulse=10u; s.count=UINT32_MAX-1u; s.initialized=1u;
    assert(signova_pulse_train_count_u32(&s,11u,5u,&n) && n==UINT32_MAX);
    assert(signova_pulse_train_count_u32(&s,12u,5u,&n) && n==UINT32_MAX);
    assert(!signova_pulse_train_count_u32(&s,0u,0u,&n));
    assert(!signova_pulse_train_count_u32(&s,0u,UINT32_C(0x80000000),&n));
    { signova_pulse_train_state bad={0u,0u,2u}, old=bad; uint32_t prev=n;
      assert(!signova_pulse_train_count_u32(&bad,0u,1u,&n));
      assert(bad.initialized==old.initialized && n==prev); }
    assert(!signova_pulse_train_count_u32(&s,0u,5u,NULL));
    return 0;
}
