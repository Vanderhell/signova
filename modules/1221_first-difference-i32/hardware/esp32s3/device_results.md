# ESP32-S3 validation: `rm_first_difference_i32`

## Target and setup

- Board: ESP32-S3 USB Serial/JTAG, MAC `3c:0f:02:d9:76:f0`, CPU 240 MHz.
- Build/upload: Arduino CLI 1.4.1, ESP32 core 3.3.10.
- Harness footprint: 280,283 bytes flash; 22,508 bytes globals.
- Harness calls production source. Python arbitrary-precision differences are the independent oracle.

## Results

Three reset-separated sessions each checked 10,000 arrays (30,000 total), lengths 0–64. Inputs included `INT32_MIN/MAX`, representable signed-span boundaries, overflow at the first or later difference, and seeded full-domain arrays. Every output matched the Python integer oracle; overflow left all output sentinels untouched.

| Session | Valid arrays | Rejected overflow | Mean cycles/array | Maximum observed |
|---|---:|---:|---:|---:|
| 1 | 2,786 | 7,214 | 253.17 | 4,870 |
| 2 | 2,837 | 7,163 | 250.12 | 4,506 |
| 3 | 2,927 | 7,073 | 250.43 | 5,323 |
| Total | 8,550 | 21,450 | 251.24 | 5,323 |

Latency is per variable-length array in the tested workload, not per sample, and the maximum is not a WCET guarantee. Stateless batch transform; long-run state testing does not apply.

## Embedded use and cost

Useful for ADC/DSP slopes, vibration/current telemetry, or counter-delta batches where every difference must fit int32 and the caller must not observe partial output. Two passes provide atomic failure; an unchecked one-pass caller loop is faster if bounds already prove safety. Host GCC object text is 264 bytes with 32-byte reported stack. GCC strict and Clang strict/clang-cl `/W4 /WX`, production contract tests, and 147,656 Python differential/property cases passed. Sanitizer runtimes unavailable.
