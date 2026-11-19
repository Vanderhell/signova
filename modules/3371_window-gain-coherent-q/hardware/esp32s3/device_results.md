# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; `arduino-cli compile --fqbn esp32:esp32:esp32s3` passed.
- Arduino CLI reports 278,779 B program storage and 21,436 B global RAM.
- Firmware uploaded to the device and esptool verified the written image.

## Differential runs

Each result was compared with an independent Python `fractions.Fraction` mean and exact nearest/ties-to-even rounding.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3371c0de` | 23,917 | 0 | 583.29 | 3,686 |
| `0x3371c0df` | 23,917 | 0 | 587.68 | 3,699 |
| `0x3371c0e0` | 23,917 | 0 | 584.85 | 3,936 |

Total: 71,751 calls and zero mismatches. Each run covers all 3,905 vectors of lengths 1–5 over `{-2,-1,0,1,2}`, empty and singleton input, signed int32 endpoints, positive/negative ties, null input/output combinations with output-sentinel preservation, and 20,000 seeded full-width vectors of lengths 1–64. Average cost is 2.43–2.45 us per array at 240 MHz. The maximum observation can include interrupts and is not a WCET guarantee. The function is stateless; no long-run state test applies.

## Embedded use and conclusion

On-device results support the arithmetic and failure contract for small/medium coefficient arrays used in FFT window coherent-gain calibration. The O(count) scan cost grows with array length and should be included in a frame's DSP budget; fixed windows can have coherent gain precomputed. The candidate remains `SPECIALIZED` and isolated to spectral calibration.
