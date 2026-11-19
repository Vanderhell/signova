#include "pc_chirp_linear_step_q.h"
#include <assert.h>
#include <stdint.h>
int main(void)
{
    uint32_t phase=UINT32_C(0xfffffff0), tuning=UINT32_C(0x7fffff01);
    const uint32_t initial_phase=phase, initial_tuning=tuning;
    const int32_t slope=-(INT32_C(1)<<20)+3;
    const uint32_t triangular=(uint32_t)((uint64_t)1000000u*999999u/2u);
    for(uint32_t n=0;n<1000000u;++n)
        assert(pc_experiment_chirp_linear_step_q(&phase,&tuning,slope));
    assert(phase==initial_phase+UINT32_C(1000000)*initial_tuning+
                   (uint32_t)slope*triangular);
    assert(tuning==initial_tuning+(uint32_t)slope*UINT32_C(1000000));
    return 0;
}
