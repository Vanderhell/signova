#include <signova/signova_fft_butterfly_q.h>
#include <stddef.h>
static int64_t round_q30_to_q15(int64_t value)
{
    uint64_t m=(uint64_t)(value<0?-value:value),q=m>>15,r=m&UINT64_C(32767);
    if(r>UINT64_C(16384)||(r==UINT64_C(16384)&&(q&1u)))++q;
    return value<0?-(int64_t)q:(int64_t)q;
}
bool signova_experiment_fft_butterfly_q(const signova_experiment_complex_q15 *a,const signova_experiment_complex_q15 *b,const signova_experiment_twiddle_q15 *w,signova_experiment_complex_wide_q15 *out_a,signova_experiment_complex_wide_q15 *out_b)
{
    int64_t re,im,wrb_re,wrb_im;
    signova_experiment_complex_wide_q15 xa,xb;
    if(a==NULL||b==NULL||w==NULL||out_a==NULL||out_b==NULL||out_a==out_b) return false;
    if(w->real_q15 < -32768||w->real_q15 > 32768||w->imag_q15 < -32768||w->imag_q15 > 32768) return false;
    re=(int64_t)b->real_q15*w->real_q15-(int64_t)b->imag_q15*w->imag_q15;
    im=(int64_t)b->real_q15*w->imag_q15+(int64_t)b->imag_q15*w->real_q15;
    wrb_re=round_q30_to_q15(re); wrb_im=round_q30_to_q15(im);
    xa.real_q15=(int32_t)a->real_q15+(int32_t)wrb_re; xa.imag_q15=(int32_t)a->imag_q15+(int32_t)wrb_im;
    xb.real_q15=(int32_t)a->real_q15-(int32_t)wrb_re; xb.imag_q15=(int32_t)a->imag_q15-(int32_t)wrb_im;
    *out_a=xa; *out_b=xb; return true;
}
