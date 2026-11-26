#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static uint64_t isqrt_u64(uint64_t x)
{
    uint64_t bit=UINT64_C(1)<<62,r=0;
    while(bit>x)bit>>=2;
    while(bit){if(x>=r+bit){x-=r+bit;r=(r>>1)+bit;}else r>>=1;bit>>=2;}
    return r;
}

bool signova_signal_ac_rms_i32(const int16_t *samples,uint16_t count,uint32_t *rms)
{
    int64_t sum=0;uint64_t squares=0,d,n2,left,right;uint32_t i,q;
    if(samples==NULL||rms==NULL||count==0u||count>256u)return false;
    for(i=0;i<count;++i){int64_t x=samples[i];sum+=x;squares+=(uint64_t)(x*x);}
    d=(uint64_t)count*squares-(uint64_t)(sum*sum);
    n2=(uint64_t)count*count;q=(uint32_t)(isqrt_u64(d)/count);
    left=4u*d;right=(uint64_t)(2u*q+1u)*(2u*q+1u)*n2;
    if(left>right||(left==right&&(q&1u)))++q;
    *rms=q;return true;
}
