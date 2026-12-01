# Audit summary

## Public API

The installed library provides 79 callable C99 functions across 78 operation headers and an aggregate header. Public function and type names use the signova_ namespace. The implementation uses independent translation units for selective integration.

## Host validation

- GCC 16.1.0 strict C99 Debug and Release: 144/144 CTest PASS each.
- MSVC 19.42.34444 and ClangCL 19.1.5 strict Debug and Release: 143/143 PASS each; one optional wide-integer reference test is unavailable in those configurations.
- Public header compilation, C++ inclusion/linking, installed-package consumption, add_subdirectory integration, selected-source integration, and whole-archive linking passed in local checks.

The test sources contain direct calls for all 79 public functions. Direct-call coverage does not prove complete semantic coverage.

## Remaining limits

ASan and UBSan: NOT RUN. Current ESP32-S3 API validation: HW NOT VERIFIED. Per-operation timing and isolated flash, static RAM, and stack: NOT MEASURED. Contract-by-contract numerical review remains in progress.