# Signova audit status

## Product inventory

The installed product exposes **79 callable C APIs** across 78 operation headers, plus the aggregate `signova.h`. Each public function and public type uses the `signova_` namespace; public guards and constants use `SIGNOVA_`. There are 78 operation translation units because the running peak-to-peak reset/update functions share one source. The FIR gain summation helper is private `static inline` support and is not an exported API.

The public function bodies were migrated by namespace and include-path substitution; no numerical algorithm was intentionally changed. Baseline public headers, implementation sources, tests, module snapshots, and catalogs were preserved under `tests/` and are excluded from installation. Full library-wide provenance reconciliation and cross-product ownership review remain incomplete.

## Current verification

- Direct API calls: **79/79**. The preserved root suite has direct calls for 52 APIs; `tests/direct_coverage_gaps.c` adds representative valid-input calls for the remaining 27. This does not establish full semantic coverage for every operation.
- GCC 16.1.0, x86_64 UCRT, strict warnings: Debug **144/144**, Release **144/144**.
- MSVC 19.42.34444, strict warnings: Debug **143/143**, Release **143/143**. The compiler does not support the optional `__int128` oracle.
- ClangCL 19.1.5, strict warnings: Debug **143/143**, Release **143/143**. The Windows linker/runtime cannot resolve the compiler's `__udivti3`/`__umodti3` helpers for the optional 128-bit oracle, so CMake skips that one test.
- Standalone Clang GNU-driver configuration: NOT RUN; this installation cannot link the Windows CRT import libraries `oldnames.lib` and `msvcrtd.lib`.
- GCC ASan and UBSan: NOT RUN; the installed GCC reports no sanitizer runtime archive.
- C header checks: 78 operation headers plus aggregate header compile independently; aggregate C++ inclusion/link passes.
- Package `find_package`, `add_subdirectory`, direct selected-source C99 integration, optional example, whole-archive link and symbol scan: PASS. The archive defines 79 namespaced public functions and no unnamespaced global symbols.
- Remote Actions on commit `6b4a868026ac4497105a4f5ff24f412c6e6d5e34`: NOT RUN; run `45848251227` failed before all eight jobs entered a step because GitHub reported failed recent payments or an account spending-limit restriction.
- ESP32-S3: **HW NOT VERIFIED**. Timing, isolated flash/RAM and stack are NOT MEASURED.

The checks establish build and regression evidence, not exhaustive mathematical correctness. Contract-by-contract independent oracle review, complete cross-library integration, sanitizer execution, and hardware validation remain open. Overall status: **PARTIAL**.

## Product API naming migration

Research-state suffixes were removed from the public signal-processing API symbols and affected headers, and the FFT value types were renamed consistently. Source algorithms were not changed.

- Current API naming revision: MSVC 19.42.34444.0 strict Debug/Release, **143/143 CTest PASS** in each configuration; one optional `__int128` test not run on MSVC.
