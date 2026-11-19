# ESP32-S3 device validation

## Hardware and build

- Board: ESP32-S3 v0.2, 240 MHz, USB-Serial/JTAG (COM36).
- Arduino ESP32 core 3.3.10; `arduino-cli compile --fqbn esp32:esp32:esp32s3` passed.
- Firmware: 278,595 B flash image accounting reported by Arduino CLI; 21,436 B global RAM.
- Firmware was uploaded and flash contents verified by esptool.

## Differential runs

The device result for each input was compared with an independent Python `fractions.Fraction` exact-rational oracle and ties-to-even `round`.

| Seed | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---:|---:|---:|---:|
| `0x3362c0de` | 37,444 | 0 | 222.83 | 4,560 |
| `0x3362c0df` | 37,444 | 0 | 222.87 | 7,035 |
| `0x3362c0e0` | 37,444 | 0 | 228.09 | 7,234 |

Total: 112,332 device calls, zero mismatches. The test set per run includes every index for lengths 1–65 and F=0..7 (17,160 combinations), endpoint/center and invalid cases through `UINT32_MAX` lengths, and 20,000 deterministic full-width random inputs. It checks false-return output preservation using the `0x5a5a5a5a` sentinel. Average measured time was 0.93–0.95 µs/call at 240 MHz. Maximum cycle observations include scheduling/interrupt effects and are not a hard worst-case bound.

## Embedded use and conclusion

The device evidence confirms the production candidate's exact coefficient semantics on this ESP32-S3 and shows a low average cost for an on-demand symmetric window coefficient. A 64-bit division remains in the implementation, so fixed-window real-time code may prefer a precomputed table. This candidate remains `SPECIALIZED` for variable-length embedded spectral analysis; it is not promoted into the general public API.
