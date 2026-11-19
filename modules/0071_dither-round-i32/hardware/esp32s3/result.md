# ESP32-S3 device result: `rm_dither_round_i32`

## Outcome

PASS on the ESP32-S3 dongle at 240 MHz. Category: stochastic fixed-point quantization and error dithering.

## Contract and embedded use

Given signed integer `value`, positive `step`, and caller-supplied `random_below_step` in `[0, step)`, the function selects the upper adjacent multiple with probability threshold `remainder/step` under a uniform sample. Thus the expected output equals the input. The function does not create randomness. It is useful in sensor, audio/DSP, and control pipelines where unbiased quantization error matters and the firmware already has a suitable random source.

Deterministic nearest rounding is cheaper and preferable when repeatable outputs matter. Modulo-reducing a random word may bias samples when `step` is not a power of two; source quality, entropy, and correlations are caller responsibilities. Calls near signed limits can fail for an unrepresentable selected neighbor.

## Device and build

- Board: ESP32-S3, USB-Serial/JTAG, 240 MHz
- Arduino ESP32 core: 3.3.10
- Compiler: Xtensa GCC 14.2.0
- FQBN: `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`
- Sketch footprint: 310,648 bytes flash and 22,192 bytes global RAM, including Arduino runtime and harness.

## Verification

- Boundary and invalid tests include `INT32_MIN`, `INT32_MAX`, negative values, exact multiples, zero/negative step, sample equal to step, and output preservation.
- Exhaustive differential mapping: 139,264 triples (`value=-512..511`, `step=1..16`, every valid sample).
- Exact finite-sample expectation: for every `value=-32..32` and `step=1..16`, summed all outputs over all samples and verified `sum == step*value` (1,040 value/step pairs).
- One million deterministic full-width triples, seed `0x524D0071`.
- Widened integer floor-division oracle checks adjacent multiples and representability. The million generated samples validate the mapping; their modulo generation is not asserted to be statistically uniform.
- All checks passed. Stress checksum: `3643166787`.

## Timing

25 batches of 10,000 primitive calls at 240 MHz with `value=123456789`, `step=1024`, sample `300`:

- Mean: 27,129 cycles per 100 calls = 271.29 cycles/call
- Minimum: 27,125 cycles per 100 calls = 271.25 cycles/call
- Maximum: 27,140 cycles per 100 calls = 271.40 cycles/call
- One-million-case differential run: 559,970,851 cycles, including the reference checks.

The signed divide/remainder cost should be evaluated for the actual control-loop budget. Complete sketch footprint is not a production-only primitive measurement.

## Raw device output

```text
RMDEVICE|rm_dither_round_i32|PASS|stress=1000000|exhaustive=139264|mean_cases=1040|checksum=3643166787|stress_cycles=559970851|batch=10000|min_cycles_x100=27125|mean_cycles_x100=27129|max_cycles_x100=27140|cpu_mhz=240
```
