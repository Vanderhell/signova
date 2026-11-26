#include <signova/signova_twiddle_q.h>
#include <stddef.h>
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
int main(void){int32_t c=9,s=8;CHECK(signova_experiment_twiddle_q(0u,&c,&s)&&c==32768&&s==0);CHECK(signova_experiment_twiddle_q(UINT32_C(0x40000000),&c,&s)&&c==0&&s==32768);CHECK(signova_experiment_twiddle_q(UINT32_C(0x80000000),&c,&s)&&c==-32768&&s==0);CHECK(signova_experiment_twiddle_q(UINT32_C(0xc0000000),&c,&s)&&c==0&&s==-32768);c=9;s=8;CHECK(!signova_experiment_twiddle_q(0u,NULL,&s));CHECK(!signova_experiment_twiddle_q(0u,&c,&c)&&c==9);return 0;}
