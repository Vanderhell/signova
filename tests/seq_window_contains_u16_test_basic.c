#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <signova/signova_seq_window_contains_u16.h>
int main(void){
    uint32_t n=65536u; (void)n;
    for(uint32_t start=0;start<256;start++)for(uint32_t index=0;index<256;index++)for(uint32_t length=0;length<128;length++){
        bool contains=false; uint16_t d=(uint16_t)((uint16_t)index-(uint16_t)start);
        assert(signova_seq_window_contains_u16((uint16_t)start,(uint16_t)index,(uint16_t)length,&contains));
        assert(contains==(d<length));
    }
    bool out=true; assert(!signova_seq_window_contains_u16(0,0,0x8000,&out)&&out);
    assert(!signova_seq_window_contains_u16(0,0,UINT16_MAX,&out)&&out);
    assert(!signova_seq_window_contains_u16(0,0,0,0));
    return 0;
}
