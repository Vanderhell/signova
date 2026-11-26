#include <signova/signova_pcm_envelope_q.h>
#include <stddef.h>

bool signova_pcm_envelope_q_experiment(int32_t sample, uint32_t attack_alpha_q16,
                                  uint32_t release_alpha_q16,
                                  uint32_t *envelope)
{
    uint32_t target;
    uint32_t alpha;
    int64_t delta, product, adjustment, next;
    uint64_t magnitude, quotient, remainder;

    if (envelope == NULL || attack_alpha_q16 > 65536u ||
        release_alpha_q16 > 65536u || *envelope > UINT32_C(2147483648)) {
        return false;
    }
    target = sample < 0 ? (uint32_t)(-(int64_t)sample) : (uint32_t)sample;
    alpha = target > *envelope ? attack_alpha_q16 : release_alpha_q16;
    delta = (int64_t)target - (int64_t)*envelope;
    product = delta * (int64_t)alpha;
    magnitude = product < 0 ? (uint64_t)(-product) : (uint64_t)product;
    quotient = magnitude / 65536u;
    remainder = magnitude % 65536u;
    if (remainder > 32768u ||
        (remainder == 32768u && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    adjustment = product < 0 ? -(int64_t)quotient : (int64_t)quotient;
    next = (int64_t)*envelope + adjustment;
    *envelope = (uint32_t)next;
    return true;
}
