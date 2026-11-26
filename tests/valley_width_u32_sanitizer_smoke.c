#include <signova/signova_valley_width_u32.h>

#include <limits.h>
#include <stdint.h>

int main(void)
{
    const int32_t signal[] = {INT32_MAX, 0, INT32_MIN, 0, INT32_MAX};
    uint32_t width = 0u;
    if (!signova_valley_width_u32(signal, 5u, 2u, SIZE_MAX, &width) ||
        width != 2u * 65536u) return 1;
    width = 77u;
    if (signova_valley_width_u32(signal, 65537u, 2u, 1u, &width) || width != 77u)
        return 2;
    return 0;
}
