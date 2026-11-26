#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

bool signova_signal_saturation_ratio_q(const int32_t *samples,uint32_t count,uint32_t *q16_16)
{
    uint32_t clipped=0,i,q,r;uint64_t scaled,twice;
    if(samples==NULL||q16_16==NULL||count==0u)return false;
    for(i=0;i<count;++i)if(samples[i]==INT32_MIN||samples[i]==INT32_MAX)++clipped;
    scaled=(uint64_t)clipped<<16;q=(uint32_t)(scaled/count);r=(uint32_t)(scaled%count);twice=(uint64_t)r*2u;
    if(twice>count||(twice==count&&(q&1u)))++q;
    *q16_16=q;return true;
}
