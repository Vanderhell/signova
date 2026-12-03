# Testing

## Run the test suite

```sh
cmake -S . -B build -DSIGNOVA_BUILD_TESTS=ON -DSIGNOVA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory with CMAKE_BUILD_TYPE=Release. Test checks remain active in Release.

## Recorded results

| Compiler | Debug | Release |
|---|---:|---:|
| GCC 16.1.0 | 150/150 PASS | 150/150 PASS |
| MSVC 19.42.34444 | 149/149 PASS | 149/149 PASS |
| ClangCL 19.1.5 | 149/149 PASS | 149/149 PASS |

The suite directly calls all 79 public APIs. It includes per-header C compilation and aggregate C++ inclusion/link checks. Optional wide-integer tests are included when the compiler and runtime support them.

ASan and UBSan: NOT RUN. ESP32-S3 API-level validation: HW NOT VERIFIED. Per-API cycles and isolated flash, static RAM, and stack: NOT MEASURED. Passing these finite suites is not exhaustive proof.

The Goertzel phase regression test includes `{-3, 2}` with coefficient `32767`: this nonzero input must succeed with Q0.32 phase `0xC0000000`. It guards against truncating the fractional imaginary component to zero before phase evaluation.

`signal_shape_factors_differential.c` runs 100,000 deterministic sample blocks against independent references for the Q16.16 form, impulse, and clearance factors. The impulse reference uses widened integer sums and the documented truncating quotient; the form-factor reference computes `floor(sqrt(count * sum(x²)) * 65536 / sum(|x|))` in long double, with an observed tolerance of one Q16.16 code for the production fixed-point approximation. The clearance reference uses `sqrtl` for each magnitude and an exact widened Q16.16 quotient. Tests include zero blocks, invalid counts, null input, and `INT16_MIN`/`INT16_MAX`.

`signal_offset_ac_rms_differential.c` runs 100,000 deterministic blocks for both the signed-32 arithmetic mean and signed-16 AC RMS. The mean oracle rounds the absolute widened sum to nearest-even before applying its sign; the RMS oracle computes centered variance in widened integer arithmetic, uses `sqrtl` for the initial root, and checks the exact nearest-even midpoint with integer products. Both operations include invalid-input/output-preservation cases; the tests also cover negative half-way means and `INT16_MIN`/`INT16_MAX` RMS inputs.

`clip_saturation_differential.c` checks 100,000 deterministic blocks against direct endpoint counting and an independent nearest-even rational reference for the Q16.16 saturation ratio. It includes empty/null handling for the count operation, failure preservation, and an all-saturated boundary block.

`nco_frequency_word_differential.c` checks 100,000 deterministic valid frequency/sample-rate pairs against the exact rational Q0.32 result with nearest-even rounding. Boundary cases include zero frequency, maximum rate, invalid rate/frequency pairs, and the Nyquist half-turn increment.

`fft_butterfly_differential.c` checks 100,000 deterministic complex input/twiddle tuples against a widened integer complex-multiply and quotient/remainder nearest-even reference. It covers both outputs, half-way rounding, invalid twiddle bounds, null pointers, and aliased output pointers.
