#include <stddef.h>
#include <signova/signova_rc_cutoff_q.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t resistance, capacitance, expected, output;
    int expected_ok, ok;
    while (scanf("%" SCNu32 " %" SCNu32 " %d %" SCNu32,
                 &resistance, &capacitance, &expected_ok, &expected) == 4) {
        output = UINT32_C(0x12345678);
        ok = signova_rc_cutoff_q(resistance, capacitance, &output) ? 1 : 0;
        if (ok != expected_ok || output != expected) return 1;
    }
    output = 123u;
    if (signova_rc_cutoff_q(1u, 1u, NULL)) return 2;
    if (signova_rc_cutoff_q(0u, 1u, &output) || output != 123u) return 3;
    if (signova_rc_cutoff_q(1u, 0u, &output) || output != 123u) return 4;
    puts("PASS: RC cutoff parameter validation and atomic failures");
    return 0;
}
