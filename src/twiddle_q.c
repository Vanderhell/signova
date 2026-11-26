#include <signova/signova_twiddle_q.h>
#include <stddef.h>
static const int64_t atan_turns_q31[16]={INT64_C(268435456), INT64_C(158466703), INT64_C(83729454), INT64_C(42502378), INT64_C(21333666), INT64_C(10677233), INT64_C(5339919), INT64_C(2670123), INT64_C(1335082), INT64_C(667543), INT64_C(333772), INT64_C(166886), INT64_C(83443), INT64_C(41722), INT64_C(20861), INT64_C(10430)};
static int64_t shift_zero(int64_t value,unsigned shift){uint64_t m=(uint64_t)(value<0?-value:value);int64_t q=(int64_t)(m>>shift);return value<0?-q:q;}
static int32_t round_q30_to_q15(int64_t value){uint64_t m=(uint64_t)(value<0?-value:value),q=m>>15,r=m&UINT64_C(32767);if(r>UINT64_C(16384)||(r==UINT64_C(16384)&&(q&1u)))++q;return value<0?-(int32_t)q:(int32_t)q;}
bool signova_experiment_twiddle_q(uint32_t phase_q0_32,int32_t *cos_q15,int32_t *sin_q15){
    uint32_t quadrant=phase_q0_32>>30,offset=phase_q0_32&UINT32_C(0x3fffffff);int64_t x=INT64_C(652032874),y=0,z=(int64_t)(offset>>1),sx,sy;unsigned i;int32_t c,s;
    if(cos_q15==NULL||sin_q15==NULL||cos_q15==sin_q15)return false;
    if(offset==0u){
        static const int32_t axis_cos[4]={32768,0,-32768,0};
        static const int32_t axis_sin[4]={0,32768,0,-32768};
        *cos_q15=axis_cos[quadrant];
        *sin_q15=axis_sin[quadrant];
        return true;
    }
    for(i=0u;i<16u;++i){if(z>=0){sx=shift_zero(x,i);sy=shift_zero(y,i);x-=sy;y+=sx;z-=atan_turns_q31[i];}else{sx=shift_zero(x,i);sy=shift_zero(y,i);x+=sy;y-=sx;z+=atan_turns_q31[i];}}
    c=round_q30_to_q15(x);s=round_q30_to_q15(y);
    if(quadrant==0u){*cos_q15=c;*sin_q15=s;}
    else if(quadrant==1u){*cos_q15=-s;*sin_q15=c;}
    else if(quadrant==2u){*cos_q15=-c;*sin_q15=-s;}
    else{*cos_q15=s;*sin_q15=-c;}
    return true;
}
