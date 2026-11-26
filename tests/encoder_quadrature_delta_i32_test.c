#include <signova/signova_encoder_quadrature_delta_i32.h>
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
int main(void)
{
    static const int32_t expected[16] = {0,1,-1,99,-1,0,99,1,1,99,0,-1,99,-1,1,0};
    uint32_t p,c; int32_t d;
    for(p=0;p<4u;++p) for(c=0;c<4u;++c) {
        d=99;
        if(expected[p*4u+c]==99) assert(!signova_encoder_quadrature_delta_i32(p,c,&d) && d==99);
        else assert(signova_encoder_quadrature_delta_i32(p,c,&d) && d==expected[p*4u+c]);
    }
    d=77; assert(!signova_encoder_quadrature_delta_i32(4u,0u,&d) && d==77);
    assert(!signova_encoder_quadrature_delta_i32(0u,4u,&d) && d==77);
    assert(!signova_encoder_quadrature_delta_i32(0u,1u,NULL));
    { static const uint32_t order[4]={0u,1u,3u,2u}; uint32_t i; int64_t total=0; uint32_t state=0;
      for(i=0;i<1000000u;++i) { uint32_t next=order[(i+1u)&3u];
        assert(signova_encoder_quadrature_delta_i32(state,next,&d) && d==1); total+=d; state=next; }
      assert(total==1000000 && state==0u);
    }
    return 0;
}
