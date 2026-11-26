#include <signova/signova_goertzel_mag_q.h>
#include <signova/signova_goertzel_power_q.h>
#include <stddef.h>
static uint32_t isqrt_u64(uint64_t value)
{
    uint64_t result=0u, bit=UINT64_C(1)<<62;
    while (bit>value) bit>>=2;
    while (bit!=0u) {
        if (value>=result+bit) { value-=result+bit; result=(result>>1)+bit; }
        else result>>=1;
        bit>>=2;
    }
    return (uint32_t)result;
}
bool signova_experiment_goertzel_mag_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *magnitude_q15)
{
    uint64_t power;
    if (magnitude_q15==NULL) return false;
    if (!signova_experiment_goertzel_power_q(samples,count,coeff_q14,&power)) return false;
    *magnitude_q15=isqrt_u64(power);
    return true;
}
