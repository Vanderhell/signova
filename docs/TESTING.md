# Testing

## Registered coverage

The CMake test option is `SIGNOVA_BUILD_TESTS` and defaults to `OFF` for dependency consumers. Enabling it registers:

- 63 preserved regression/oracle test programs.
- One direct API coverage test for the 27 functions that lacked a direct call in the existing suite. These are representative valid-input smoke checks, not complete independent numerical proofs.
- 79 standalone public-header compilation checks (78 operation headers and the aggregate header).
- One aggregate C++ header and static-link check.

GCC/Clang configurations register 144 CTest entries, including an optional `__int128` differential test. MSVC/ClangCL register 143 because the optional wide oracle cannot be linked on their Windows runtime configuration. All registered tests execute in Release. Existing `assert()`-based suites are compiled through `tests/enable_assert.h`, which undefines `NDEBUG` before including `<assert.h>`.

## Host results

| Toolchain | Configuration | Result |
|---|---|---|
| GCC 16.1.0 (WinLibs, x86_64 UCRT) | Debug | PASS, 144/144 |
| GCC 16.1.0 (WinLibs, x86_64 UCRT) | Release | PASS, 144/144 |
| MSVC 19.42.34444 | Debug | PASS, 143/143 |
| MSVC 19.42.34444 | Release | PASS, 143/143 |
| ClangCL 19.1.5 | Debug | PASS, 143/143 |
| ClangCL 19.1.5 | Release | PASS, 143/143 |
| Standalone Clang GNU driver | Debug/Release | NOT RUN: Windows CRT import libraries unavailable |
| GCC AddressSanitizer | ? | NOT RUN: sanitizer runtime unavailable in installed GCC |
| GCC UndefinedBehaviorSanitizer | ? | NOT RUN: sanitizer runtime unavailable in installed GCC |

All host builds used strict compiler warnings (`-Wall -Wextra -Wpedantic -Werror` or `/W4 /WX`). The exact pushed commit `6b4a868026ac4497105a4f5ff24f412c6e6d5e34` triggered [GitHub Actions run 45848251227](https://github.com/Vanderhell/signova/actions/runs/45848251227). All eight jobs were rejected before steps began; GitHub reported failed recent payments or a spending-limit restriction. Remote validation is **NOT RUN**, not a test failure or PASS. The full independent numerical review and complete per-API boundary matrix remain unfinished; passing the local suite is not an exhaustive correctness claim.

## Integration checks

Verified with GCC 16.1.0: installed `find_package(Signova)`, `add_subdirectory()`, direct source integration with strict C99, optional example build/run, whole-archive linking, exported symbol namespace, per-header C compilation, and aggregate C++ inclusion/link.

## Reproduce

```sh
cmake -S . -B build -DSIGNOVA_BUILD_TESTS=ON -DSIGNOVA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Use a separate build directory for Release. `SIGNOVA_BUILD_INT128_REFERENCE_TESTS` controls the optional wide arithmetic oracle when the selected compiler/runtime can compile and link it.

## Product API naming migration

Historical research-state suffixes were removed from the validated signal-processing API names and the three corresponding header filenames. Public FFT value types and their references use the `signova_` namespace without research labels. Production function bodies were preserved. Current revision host checks are being run after this rename.

### Current product naming revision

MSVC 19.42.34444.0, Visual Studio 2022 x64, strict warnings passed **143/143 CTest in Debug** and **143/143 in Release** after the API and value-type rename. One optional `__int128` oracle was skipped because MSVC does not provide that extension. All standalone public headers and the aggregate C++ header check compiled.
