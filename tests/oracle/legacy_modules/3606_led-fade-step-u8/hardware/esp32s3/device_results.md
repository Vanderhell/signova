# ESP32-S3 device validation

## Hardware and build

- ESP32-S3 v0.2 at 240 MHz, USB-Serial/JTAG COM36.
- Arduino ESP32 core 3.3.10; compile/upload passed and esptool verified the flash image.
- Arduino CLI reports 278,387 B program storage and 21,436 B global RAM.

## Device differential runs

The exact U8 output was checked against a separately expressed bounded min/max step reference.

| Run | Input set | Cases | Mismatches | Mean cycles/call | Maximum observed |
|---|---|---:|---:|---:|---:|
| 1 | Exhaustive `(current,target,step)` byte cube | 16,777,216 | 0 | 28.03 | 6,209 |
| 2 | Seed `0x3606c0df` full-byte random triples | 100,000 | 0 | 28.06 | 4,143 |
| 3 | Seed `0x3606c0e0` full-byte random triples | 100,000 | 0 | 27.70 | 4,148 |

Total: 16,977,216 on-device calls and zero mismatches. Exhaustive enumeration covers every boundary and all equality, zero-step, landing, saturation-to-target and no-overshoot combinations. The mean is 0.115–0.117 us per call at 240 MHz. Maximum observations include interrupt effects and are not WCET bounds. Function is stateless; each input triple is independent.

## Embedded use and conclusion

Measured cost is very low and the complete byte input domain is verified on the target. It fits caller-cadence LED/status fades that need a per-update movement cap. The rate depends on invocation frequency; fixed-duration fades should use elapsed-time interpolation, and perceptual brightness still needs a gamma mapping. The candidate remains `SPECIALIZED` and research-only.
