#include <signova/signova_spectral_centroid_q.h>
#include <stddef.h>
bool signova_experiment_spectral_centroid_q(const uint32_t *weights,uint32_t count,uint32_t *centroid_bin_q16)
{
    uint64_t total=0u,weighted=0u,whole,remainder,scaled,frac,frac_remainder,twice;uint32_t i;
    if(weights==NULL||centroid_bin_q16==NULL||count==0u||count>256u)return false;
    for(i=0u;i<count;++i){total+=(uint64_t)weights[i];weighted+=(uint64_t)i*weights[i];}
    if(total==0u)return false;
    whole=weighted/total;remainder=weighted%total;scaled=remainder<<16;frac=scaled/total;frac_remainder=scaled%total;twice=frac_remainder*2u;
    if(twice>total||(twice==total&&(frac&1u)!=0u))++frac;
    *centroid_bin_q16=(uint32_t)((whole<<16)+frac);return true;
}
