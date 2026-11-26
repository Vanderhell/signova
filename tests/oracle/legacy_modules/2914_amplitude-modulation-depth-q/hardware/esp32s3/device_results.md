# ESP32-S3 device results: `rm_amplitude_modulation_depth_q16_16`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- Independent Python `Fraction` nearest-even oracle for `(high-low)/(high+low) * 65536`. Invalid pairs require false status and an unchanged output sentinel.
- Each run covers all 32,895 valid reduced-domain pairs (`high` 1..255, `low` 0..high), directed zero/equal/maximum/invalid/null boundaries, and 50,000 seeded uint32 pairs including reversed extrema.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 83,183 | 0 | 1.12378 us | 4,853 |
| 2 | 83,183 | 0 | 1.11706 us | 4,825 |
| 3 | 83,183 | 0 | 1.12235 us | 7,198 |
| Total | 249,549 | 0 | - | - |

All successful depths and invalid-call sentinel values matched. `low=0` returns unit depth; equal nonzero extrema return zero; zero high is rejected. Cycle maxima include interrupt variation and are not WCET guarantees. Stateless ratio conversion has no long-run behavior to test.

## Footprint

Complete Arduino serial harness: 278,491 bytes flash and 21,436 bytes global RAM, including runtime and USB. Candidate-only host GCC `-Os` object is 176 bytes text with zero data/BSS; not an MCU candidate-only link-map measurement.

## Embedded usefulness

Category: AM envelope / modulation diagnostics. Useful when firmware already has nonnegative envelope extrema and wants the conventional normalized modulation depth with scale-independent exact integer rounding. It does not extract the envelope or identify carrier extrema. Use simple range checks when only a threshold matters, and a DSP/envelope pipeline when raw waveform demodulation is also required. The single 64-bit division has a measurable MCU cost; float may be simpler where an FPU and looser determinism requirements are acceptable.
