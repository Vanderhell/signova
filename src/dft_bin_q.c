#include <signova/signova_dft_bin_q.h>
#include <stddef.h>
bool signova_experiment_dft_bin_q(const int16_t *samples, const int32_t *cos_q15, const int32_t *sin_q15, uint32_t count, int64_t *real_q30, int64_t *imag_q30)
{
    int64_t re=0, im=0; uint32_t i;
    if(samples==NULL || cos_q15==NULL || sin_q15==NULL || real_q30==NULL || imag_q30==NULL || real_q30==imag_q30 || count==0u || count>64u) return false;
    for(i=0u;i<count;++i) {
        if(cos_q15[i] < -32768 || cos_q15[i] > 32768 || sin_q15[i] < -32768 || sin_q15[i] > 32768) return false;
        re+=(int64_t)samples[i]*cos_q15[i];
        im-=(int64_t)samples[i]*sin_q15[i];
    }
    *real_q30=re; *imag_q30=im; return true;
}
