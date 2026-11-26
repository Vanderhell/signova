#include "pc_hz_from_frequency_bin_q.h"
#include "roundmath/edge_frequency_q.h"
#include <stddef.h>
bool pc_experiment_hz_from_frequency_bin_q(uint32_t bin,uint32_t sample_rate_hz,uint32_t transform_length,uint64_t *frequency_hz_q16)
{
    uint64_t numerator,whole,remainder,scaled_remainder,frac,frac_remainder,twice;
    if(frequency_hz_q16==NULL||sample_rate_hz==0u||transform_length==0u||bin>=transform_length)return false;
    numerator=(uint64_t)sample_rate_hz*bin;
    if(numerator<=UINT32_MAX){
        uint32_t small;
        if(pc_edge_frequency_q((uint32_t)numerator,transform_length,&small)){*frequency_hz_q16=small;return true;}
    }
    whole=numerator/transform_length;remainder=numerator%transform_length;
    scaled_remainder=remainder<<16;frac=scaled_remainder/transform_length;frac_remainder=scaled_remainder%transform_length;
    twice=frac_remainder*2u;
    if(twice>transform_length||(twice==transform_length&&(frac&1u)!=0u))++frac;
    *frequency_hz_q16=(whole<<16)+frac;return true;
}
