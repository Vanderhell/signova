# ESP32-S3 device results: `rm_scalar_beta_filter_q`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python `Fraction` oracle for `v_next = v_pred + round_even(beta * (x_measured-x_pred) / dt)` with raw Q16.16 beta, unsigned positive raw interval, and checked signed-int32 output.
- Each run covers 78,030 reduced-domain combinations of velocity, predicted/measured position, beta, and interval; directed signed endpoints, invalid beta/zero interval/null and overflow cases; and 50,000 seeded full-width tuples. Failed calls must preserve the output sentinel.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 128,484 | 0 | 1.37066 us | 4,186 |
| 2 | 128,484 | 0 | 1.34273 us | 4,498 |
| 3 | 128,484 | 0 | 1.34547 us | 3,841 |
| Total | 385,452 | 0 | - | - |

All results and failure sentinels matched the exact oracle. The helper is stateless; no accumulated filter trajectory is owned by this function. Cycle maxima include interrupt variation and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,647 bytes flash and 21,436 bytes global RAM, including runtime and USB serial. Candidate-only host GCC `-Os` evidence is 260 bytes `.text`, zero `.data`/`.bss`, and a 24-byte static frame; not an ESP32-only measurement.

## Embedded usefulness

Category: alpha-beta tracking / velocity correction. Useful in position-only target tracking, ranging, or sensor fusion when applying a bounded beta correction with explicit sample interval and exact widened arithmetic. It does not implement the prediction/alpha position update or manage tracker state. Use a complete filter when the caller should not own those steps; float may be preferable for wider models and non-Q16.16 units when its resource cost is acceptable.
