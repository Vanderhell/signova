#include <signova/signova_goertzel_power_q.h>
#include <stddef.h>
bool signova_experiment_goertzel_power_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint64_t *power_q30)
{
    int64_t s1=0, s2=0;
    uint32_t i;
    int64_t coefficient_product, s0, cross, power;
    if (samples == NULL || power_q30 == NULL || count == 0u || count > 16u || coeff_q14 < -32768 || coeff_q14 > 32768) return false;
    for (i=0u; i<count; ++i) {
        coefficient_product=(int64_t)coeff_q14*s1;
        /* C signed division truncates toward zero, as required by the contract. */
        s0=(int64_t)samples[i]+coefficient_product/16384-s2;
        s2=s1; s1=s0;
    }
    cross=((int64_t)coeff_q14*s1*s2)/16384;
    power=s1*s1+s2*s2-cross;
    if (power < 0) return false; /* defensive; exact bounded recurrence gives nonnegative power */
    *power_q30=(uint64_t)power;
    return true;
}
