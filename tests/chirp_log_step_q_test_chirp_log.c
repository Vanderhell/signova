#include <signova/signova_chirp_log_step_q.h>
#include <assert.h>
#include <stdint.h>
int main(void)
{
    uint32_t phase=UINT32_C(0xfffffff0),tuning=UINT32_MAX;
    for(uint32_t n=0;n<1000000u;++n)
        assert(signova_experiment_chirp_log_step_q(&phase,&tuning,UINT32_C(0x40000000)));
    assert(tuning==0u);
    phase=17u;tuning=UINT32_MAX;
    assert(!signova_experiment_chirp_log_step_q(&phase,&tuning,UINT32_MAX));
    assert(phase==17u&&tuning==UINT32_MAX);
    return 0;
}
