# ESP32-S3 result: rm_seq_window_contains_u16

## Disposition and purpose

**SPECIALIZED.** Checks membership in a forward half-open window of wrapping uint16 sequence numbers while enforcing the protocol's strict half-range length limit. Useful for packet ordering, retransmission windows, and modular counters.

## Contract exercised

For uint16 `start`, `index`, and `length`, and non-null output, require `length < 2^15`; compute `distance=(index-start) mod 2^16` and return whether `distance < length`. Length zero yields an empty window. Invalid lengths at or above `0x8000` and null output return false; output remains unchanged. The half-range restriction avoids claiming a unique forward ordering for antipodal or larger windows.

## ESP32-S3 validation

- RoundMath ESP32-S3 Dongle v0.2 on COM36, 240 MHz Xtensa LX7; compiled/flashed with Arduino ESP32 core 3.3.10.
- 343 structured boundary combinations from `{0,1,2,0x7fff,0x8000,0x8001,0xfffe,0xffff}` representatives for start/index/length (lengths `>=0x8000` rejected) individually matched the independent Python modulo-2^16 oracle.
- 4,096 structured values covering deterministic starts, wrapped offsets, and lengths through the invalid boundary, plus 8,192 seeded arbitrary uint16 triples: every result checked against Python oracle.
- Null pointer, half-range rejection and output preservation passed; firmware reported zero failures.
- Device stream took 12,773,137 us, mainly serial transfer/ACK pacing. Wrapped membership loop averaged 33 cycles/call (~0.138 us at 240 MHz); not a WCET guarantee.
- Complete test firmware 310,260 B flash (23% of 1,310,720 B); globals 22,192 B (6% of 327,680 B); free heap 352,628 B. Includes Arduino/serial harness.

## Host and footprint evidence

- Existing pytest differential suite: 1 passed. It checks equivalence with the generic ring-window formulation over structured boundary grids and 500,000 deterministic random triples.
- Host GCC C11 `-O2 -Wall -Wextra -Wconversion -Werror` smoke passed wraparound, empty interval, half-range rejection, and output preservation.
- Xtensa GCC `-Os`: `.text` 40 B, `.data`/`.bss` 0 B; stack report 32 B. No heap or lookup table.
- Clang-cl host validation unavailable because the installation lacks MSVC standard-library headers; target used Xtensa GCC.

## Embedded usefulness and alternatives

**Useful when:** validating that a sequence number is inside a bounded forward receive/retry window, comparing wrapping 16-bit timers or protocol counters, or deciding whether a packet is within a half-range-safe acceptance interval. The exact uint16 subtraction maps naturally to the protocol width.

**Not useful when:** the protocol uses a different serial-number width, a window may span half or more of the modulus, or a higher-level sequence library already defines freshness/duplicate behavior. For a plain linear counter, ordinary comparisons are simpler. Floating point cannot represent this modular ordering safely; no table or RAM is required.

## Redundancy analysis and limitations

This is a width-specific, half-range-safe specialization of the generic ring-window predicate (`rm_ring_contains_window_u32` with capacity 65,536), with a stricter maximum length and wraparound arithmetic in one small function. The generic function can express the same membership condition but does not itself impose the protocol half-range limit. Keep specialized for serial-number users; callers must still handle stale samples, duplicates, and protocol-specific acceptance policy.
