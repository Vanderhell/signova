#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool signova_nco_frequency_word_u32(uint32_t frequency_hz,uint32_t sample_rate_hz,uint32_t *word)
{
    uint64_t numerator,q,r,twice;
    if(word==NULL||sample_rate_hz==0u||frequency_hz>=sample_rate_hz)return false;
    numerator=(uint64_t)frequency_hz<<32;
    q=numerator/sample_rate_hz;r=numerator%sample_rate_hz;twice=r*2u;
    if(twice>sample_rate_hz||(twice==sample_rate_hz&&(q&1u)))++q;
    if(q==UINT64_C(0x100000000))q=0u;
    *word=(uint32_t)q;return true;
}
