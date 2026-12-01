#include <signova/signova_spectral_centroid_q.h>
#include <limits.h>
#include <stddef.h>
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
int main(void){uint32_t w[257]={0u},out=99u,i;CHECK(signova_spectral_centroid_q(w,1u,&out)==false&&out==99u);w[0]=1u;CHECK(signova_spectral_centroid_q(w,1u,&out)&&out==0u);w[0]=0u;w[1]=1u;CHECK(signova_spectral_centroid_q(w,2u,&out)&&out==65536u);w[0]=1u;CHECK(signova_spectral_centroid_q(w,2u,&out)&&out==32768u);w[0]=131071u;w[1]=1u;CHECK(signova_spectral_centroid_q(w,2u,&out)&&out==0u);w[0]=131069u;w[1]=3u;CHECK(signova_spectral_centroid_q(w,2u,&out)&&out==2u);w[0]=0u;w[1]=0u;out=77u;CHECK(!signova_spectral_centroid_q(w,2u,&out)&&out==77u);CHECK(!signova_spectral_centroid_q(NULL,1u,&out)&&out==77u);CHECK(!signova_spectral_centroid_q(w,0u,&out)&&out==77u);CHECK(!signova_spectral_centroid_q(w,257u,&out)&&out==77u);for(i=0u;i<256u;++i)w[i]=UINT32_MAX;CHECK(signova_spectral_centroid_q(w,256u,&out)&&out==UINT32_C(8355840));return 0;}
