# Performance and memory

No current-revision ESP32-S3 timing or isolated memory measurement is available.

| Metric | Status |
|---|---|
| Per-API cycle counts and timing distribution | NOT MEASURED |
| Library-only flash contribution | NOT MEASURED |
| Library static RAM contribution | NOT MEASURED |
| Stack usage | NOT MEASURED |
| ESP32-S3 clock/compiler configuration | HW NOT VERIFIED |

The library uses caller-provided input/output buffers and explicit caller-owned state. No dynamic allocation is required by the production API. These structural properties do not establish execution time, maximum stack consumption, or whole-firmware footprint. When measurements become available, separate library object contributions from startup code, runtime, and test harness.
