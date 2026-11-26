#include <signova/signova_frequency_bin_error_q.h>
#include <stddef.h>

bool signova_frequency_bin_error_q(uint32_t frequency_hz, uint32_t sample_rate_hz,
                              uint32_t transform_length, int32_t *error_q16)
{
    uint64_t product, whole, remainder, twice_remainder;
    uint64_t magnitude_remainder, scaled, fraction, fraction_remainder;
    bool round_up;

    if (error_q16 == NULL || sample_rate_hz == 0u || transform_length == 0u ||
        frequency_hz >= sample_rate_hz) {
        return false;
    }

    product = (uint64_t)frequency_hz * (uint64_t)transform_length;
    whole = product / sample_rate_hz;
    remainder = product % sample_rate_hz;
    twice_remainder = remainder * 2u;
    round_up = twice_remainder > sample_rate_hz ||
        (twice_remainder == sample_rate_hz && (whole & 1u) != 0u);

    /* Keep the unwrapped nearest bin for a circular residual near bin zero. */
    magnitude_remainder = round_up
        ? (uint64_t)sample_rate_hz - remainder
        : remainder;
    scaled = magnitude_remainder << 16;
    fraction = scaled / sample_rate_hz;
    fraction_remainder = scaled % sample_rate_hz;
    twice_remainder = fraction_remainder * 2u;
    if (twice_remainder > sample_rate_hz ||
        (twice_remainder == sample_rate_hz && (fraction & 1u) != 0u)) {
        ++fraction;
    }

    /* Exact bound is 32768 raw Q16 units (half a bin). */
    if (round_up) {
        *error_q16 = -(int32_t)fraction;
    } else {
        *error_q16 = (int32_t)fraction;
    }
    return true;
}
