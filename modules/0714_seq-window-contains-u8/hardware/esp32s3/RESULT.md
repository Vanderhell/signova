# ESP32-S3 result: rm_seq_window_contains_u8

## Disposition and purpose

**SPECIALIZED.** Tests a uint8 sequence value against a forward half-open window, rejecting window sizes that make serial-number ordering ambiguous. For small protocol counters and byte-sized sequence spaces.

## Contract exercised

Require non-null output and `length < 128`. Compute `distance=(index-start) mod 256` and return `distance < length`. Length zero is empty. Invalid lengths 128..255 return false and preserve output; all start/index byte values are valid.

## ESP32-S3 validation

- RoundMath ESP32-S3 Dongle v0.2 on COM36, 240 MHz Xtensa LX7; compiled/flashed with Arduino ESP32 core 3.3.10.
- Exhausted all 256 possible modular distances × all 256 lengths (65,536 distinct semantic input classes) on device, individually comparing each with Python modulo-256 reference.
- 4,096 further seeded cases varied the start byte and wrap position; all matched.
- Null pointer, length 128/255 rejection, empty and wrapping windows, and output preservation passed; firmware reported zero failures.
- Stream runtime 52,348,032 us due to serial output/ACK pacing. Wrapped predicate averaged 35 cycles/call (~0.146 us at 240 MHz); not a WCET guarantee.
- Full test firmware 310,152 B flash (23% of 1,310,720 B); globals 22,192 B (6% of 327,680 B); free heap after test 352,628 B. Harness included.

## Host and footprint evidence

- Candidate pytest suite: 1 passed with oracle comparison.
- Host GCC C11 `-O2 -Wall -Wextra -Wconversion -Werror` smoke passed full byte-domain boundaries, wrap, empty interval, half-range rejection and preservation.
- Xtensa GCC `-Os`: object `.text` 40 B, `.data`/`.bss` 0 B; stack report 32 B. No heap/tables.
- Clang-cl host validation unavailable (missing MSVC standard headers); target compiled using Xtensa GCC.

## Embedded usefulness and alternatives

**Useful when:** validating a forward window for compact 8-bit packet IDs, byte counters, small embedded links, or rolling sample IDs, where the protocol guarantees observations stay within the half-range.

**Not useful when:** the sequence space is 16/32-bit, the valid window can be 128 or larger, or generic protocol code already handles serial ordering. For linear counters, ordinary comparisons are clearer. Float and lookup tables are unnecessary.

## Redundancy analysis and limitations

This is the uint8 specialization of `rm_seq_window_contains_u16`; the modular arithmetic and half-range rule are identical at a smaller width. It may save casts and clarify protocol intent for byte-sized IDs but largely duplicates the wider reusable contract. Keep only in the specialized protocol category. It cannot determine freshness, missed wraps, or retransmission policy.
