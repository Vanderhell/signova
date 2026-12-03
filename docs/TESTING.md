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
| GCC 16.1.0 | 144/144 PASS | 144/144 PASS |
| MSVC 19.42.34444 | 143/143 PASS | 143/143 PASS |
| ClangCL 19.1.5 | 143/143 PASS | 143/143 PASS |

The suite directly calls all 79 public APIs. It includes per-header C compilation and aggregate C++ inclusion/link checks. Optional wide-integer tests are included when the compiler and runtime support them.

ASan and UBSan: NOT RUN. ESP32-S3 API-level validation: HW NOT VERIFIED. Per-API cycles and isolated flash, static RAM, and stack: NOT MEASURED. Passing these finite suites is not exhaustive proof.

The Goertzel phase regression test includes `{-3, 2}` with coefficient `32767`: this nonzero input must succeed with Q0.32 phase `0xC0000000`. It guards against truncating the fractional imaginary component to zero before phase evaluation.
