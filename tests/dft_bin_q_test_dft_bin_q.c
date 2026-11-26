#include <signova/signova_dft_bin_q.h>
#include <limits.h>
#include <stddef.h>
#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
int main(void){int16_t x[64]={100,0,0,0};int32_t c[64]={32768,0,-32768,0},s[64]={0,32768,0,-32768};int64_t re=99,im=98;unsigned i;CHECK(signova_experiment_dft_bin_q(x,c,s,4u,&re,&im)&&re==3276800&&im==0);x[0]=0;x[1]=100;CHECK(signova_experiment_dft_bin_q(x,c,s,4u,&re,&im)&&re==0&&im==-3276800);x[0]=100;x[1]=0;re=99;im=98;c[2]=32769;CHECK(!signova_experiment_dft_bin_q(x,c,s,4u,&re,&im)&&re==99&&im==98);c[2]=-32768;CHECK(!signova_experiment_dft_bin_q(x,c,s,0u,&re,&im)&&re==99&&im==98);CHECK(!signova_experiment_dft_bin_q(x,c,s,65u,&re,&im)&&re==99&&im==98);CHECK(!signova_experiment_dft_bin_q(x,c,s,4u,&re,&re));CHECK(!signova_experiment_dft_bin_q(NULL,c,s,4u,&re,&im));for(i=0;i<64u;++i){x[i]=INT16_MIN;c[i]=32768;s[i]=32768;}CHECK(signova_experiment_dft_bin_q(x,c,s,64u,&re,&im));CHECK(re==-INT64_C(68719476736)&&im==INT64_C(68719476736));return 0;}
