#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

bool signova_signal_clip_count_u32(const int32_t *samples,uint32_t count,uint32_t *clipped)
{
    uint32_t total=0,i;
    if(clipped==NULL||(samples==NULL&&count!=0u))return false;
    for(i=0;i<count;++i)if(samples[i]==INT32_MIN||samples[i]==INT32_MAX)++total;
    *clipped=total;return true;
}
