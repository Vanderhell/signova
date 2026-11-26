# Architecture

The production library is a C99 static target with an explicit list of 78 source translation units implementing 79 callable operations. Each public operation has a namespaced header under `include/signova/`; the aggregate header is `signova/signova.h`.

`src/internal/` contains private `static inline` support and is not installed. The production library has no operating-system, heap, or external library requirement. CMake exports `Signova::Signova`, supports install/package consumption, and keeps tests and examples opt-in.

Preserved regression and source reference files reside under `tests/` and are excluded from installation.
