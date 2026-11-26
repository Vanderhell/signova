#include <signova/signova_goertzel_phase_q.h>
#include <stddef.h>
static const int64_t atan_turns_q31[31]={INT64_C(268435456), INT64_C(158466703), INT64_C(83729454), INT64_C(42502378), INT64_C(21333666), INT64_C(10677233), INT64_C(5339919), INT64_C(2670123), INT64_C(1335082), INT64_C(667543), INT64_C(333772), INT64_C(166886), INT64_C(83443), INT64_C(41722), INT64_C(20861), INT64_C(10430), INT64_C(5215), INT64_C(2608), INT64_C(1304), INT64_C(652), INT64_C(326), INT64_C(163), INT64_C(81), INT64_C(41), INT64_C(20), INT64_C(10), INT64_C(5), INT64_C(3), INT64_C(1), INT64_C(1), INT64_C(0)};
static int64_t div_pow2_zero(int64_t value, unsigned shift)
{
    uint64_t magnitude=(uint64_t)(value<0 ? -value : value);
    int64_t shifted=(int64_t)(magnitude >> shift);
    return value<0 ? -shifted : shifted;
}
static uint32_t isqrt_u64(uint64_t value)
{
    uint64_t result=0u, bit=UINT64_C(1)<<62;
    while(bit>value) bit>>=2;
    while(bit!=0u) { if(value>=result+bit){value-=result+bit;result=(result>>1)+bit;}else result>>=1; bit>>=2; }
    return (uint32_t)result;
}
static int32_t atan2_turns_q31(int64_t y, int64_t x)
{
    int64_t z=0, maxv, sx, sy; unsigned i;
    if(x==0 && y==0) return 0;
    if(x<0) { if(y>=0) z=INT64_C(1073741824); else z=-INT64_C(1073741824); x=-x; y=-y; }
    maxv=(x>y?x:y); if(y<0 && -y>maxv) maxv=-y;
    while(maxv < (INT64_C(1)<<48)) { x*=2; y*=2; maxv*=2; }
    for(i=0u;i<31u;++i) {
        if(y>0) { sx=div_pow2_zero(x,i); sy=div_pow2_zero(y,i); x+=sy; y-=sx; z+=atan_turns_q31[i]; }
        else if(y<0) { sx=div_pow2_zero(x,i); sy=div_pow2_zero(y,i); x-=sy; y+=sx; z-=atan_turns_q31[i]; }
    }
    return (int32_t)z;
}
bool signova_experiment_goertzel_phase_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *phase_q0_32)
{
    int64_t s1=0,s2=0,prod,s0,sn,re,im; uint64_t sin_sq; uint32_t sin_q15; int32_t phase_signed; uint32_t i;
    if(samples==NULL || phase_q0_32==NULL || count==0u || count>16u || coeff_q14 < -32768 || coeff_q14 > 32768) return false;
    for(i=0u;i<count;++i) { prod=(int64_t)coeff_q14*s1; s0=(int64_t)samples[i]+prod/16384-s2; s2=s1; s1=s0; }
    prod=(int64_t)coeff_q14*s1; sn=prod/16384-s2;
    re=sn-((int64_t)coeff_q14*s1)/32768;
    sin_sq=UINT64_C(1073741824)-(uint64_t)((int64_t)coeff_q14*coeff_q14);
    sin_q15=isqrt_u64(sin_sq);
    /* Keep the fractional Q15 component until after atan2; truncating it here
       can turn a nonzero signal into the zero vector. */
    im=(int64_t)sin_q15*s1;
    re*=32768;
    if(re==0 && im==0) return false;
    if(re==0){*phase_q0_32=im>0?UINT32_C(0x40000000):UINT32_C(0xC0000000);return true;}
    if(im==0){*phase_q0_32=re>0?UINT32_C(0):UINT32_C(0x80000000);return true;}
    phase_signed=atan2_turns_q31(im,re);
    *phase_q0_32=((uint32_t)phase_signed)<<1;
    return true;
}
