#include <signova/signova_fft_hz_bin_q.h>
#include <stddef.h>

bool signova_fft_hz_bin_q(uint32_t frequency_hz, uint32_t sample_rate_hz,
                     uint32_t transform_length, uint32_t *bin_q16)
{
    uint64_t product, whole, remainder, scaled_remainder, fraction, rem;
    if (bin_q16 == NULL || sample_rate_hz == 0u || transform_length == 0u ||
        frequency_hz >= sample_rate_hz) return false;
    product = (uint64_t)frequency_hz * transform_length;
    whole = product / sample_rate_hz;
    remainder = product % sample_rate_hz;
    if (whole >= UINT64_C(65536)) return false;
    scaled_remainder = remainder << 16;
    fraction = scaled_remainder / sample_rate_hz;
    rem = scaled_remainder % sample_rate_hz;
    if (rem > (uint64_t)sample_rate_hz-rem ||
        (rem == (uint64_t)sample_rate_hz-rem && (fraction&1u))) ++fraction;
    whole = (whole << 16) + fraction;
    if (whole > UINT32_MAX) return false;
    *bin_q16 = (uint32_t)whole;
    return true;
}
