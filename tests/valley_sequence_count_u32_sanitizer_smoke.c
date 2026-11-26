#include <stddef.h>
#include <signova/signova_valley_sequence_count_u32.h>

#include <limits.h>
#include <stdint.h>

int main(void)
{
    const int32_t signal[] = {INT32_MAX, INT32_MIN, INT32_MAX, 0, -1, 0};
    uint32_t valleys = 0u;
    if (!signova_valley_sequence_count_u32(signal, 6u, &valleys) || valleys != 2u)
        return 1;
    if (!signova_valley_sequence_count_u32(NULL, 0u, &valleys) || valleys != 0u)
        return 2;
    return 0;
}
