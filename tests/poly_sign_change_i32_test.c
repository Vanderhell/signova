#include <signova/signova_poly_sign_change_i32.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t s=895123;static uint32_t r(void){s^=s<<13;s^=s>>17;s^=s<<5;return s;}
static int oracle(int32_t a,int32_t b){return (a<0&&b>0)||(a>0&&b<0);}
int main(void){for(int a=-128;a<=127;a++)for(int b=-128;b<=127;b++)assert(signova_poly_sign_change_i32(a,b)==oracle(a,b));for(int i=0;i<500000;i++){int32_t a=(int32_t)r(),b=(int32_t)r();assert(signova_poly_sign_change_i32(a,b)==oracle(a,b));}assert(!signova_poly_sign_change_i32(INT32_MIN,0));assert(signova_poly_sign_change_i32(INT32_MIN,INT32_MAX));puts("PASS 65536 exhaustive pairs +500000 seeded full-width pairs");return 0;}
