# Signova API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **80**. Candidate source packages assigned: **80**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_ac_dc_offset_q15_experiment`

- Header: `include/pc_ac_dc_offset_q15_experiment.h`
- Declaration: `bool pc_ac_dc_offset_q15_experiment(const int16_t *samples, uint16_t count, int32_t *offset_q15);`
- Header description: Estimate the DC offset of a signed Q15 int16 block as its arithmetic mean, rounded to nearest-even raw Q15 code. Count must be 1..256. Invalid pointers/count return false and preserve *offset_q15.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2692_ac-dc-offset-q_pc_ac_dc_offset_q15_experiment.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ac_form_factor_q_experiment`

- Header: `include/pc_ac_form_factor_q_experiment.h`
- Declaration: `bool pc_ac_form_factor_q_experiment(const int16_t *samples, uint16_t count, uint32_t *out_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2694_ac-form-factor-q_pc_ac_form_factor_q_experiment.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ac_peak_q15_experiment`

- Header: `include/pc_ac_peak_q15_experiment.h`
- Declaration: `bool pc_ac_peak_q15_experiment(const int16_t *samples, uint16_t count, uint32_t *peak_q15);`
- Header description: Return max(abs(sample - exact_block_mean)) in Q15 raw sample codes, rounded to nearest-even. Accepts 1..256 signed Q15 int16 samples. Output uses uint32 because valid AC deviation can exceed INT16_MAX. Invalid pointers/count return false and preserve *peak_q15.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2682_ac-peak-q_pc_ac_peak_q15_experiment.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_amplitude_modulation_depth_q16_16`

- Header: `include/pc_amplitude_modulation_depth_q16_16.h`
- Declaration: `bool pc_amplitude_modulation_depth_q16_16(uint32_t low, uint32_t high, uint32_t *depth_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2914_amplitude-modulation-depth-q_pc_amplitude_modulation_depth_q16_16.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_boxcar_filter_i32`

- Header: `include/pc_boxcar_filter_i32.h`
- Declaration: `bool pc_boxcar_filter_i32(const int32_t *samples, uint8_t count, int32_t *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0401_boxcar-filter-i32_pc_boxcar_filter_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_dds_freq_to_step_u32`

- Header: `include/pc_dds_freq_to_step_u32.h`
- Declaration: `bool pc_dds_freq_to_step_u32(uint32_t frequency_hz, uint32_t sample_rate_hz, uint32_t *step);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3382_dds-freq-to-step-u32_pc_dds_freq_to_step_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_dds_step_to_freq_q`

- Header: `include/pc_dds_step_to_freq_q.h`
- Declaration: `bool pc_dds_step_to_freq_q(uint32_t step_q0_32, uint32_t sample_rate_hz, uint32_t *frequency_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3383_dds-step-to-freq-q_pc_dds_step_to_freq_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_debounce_edge_lockout`

- Header: `include/pc_debounce_edge_lockout.h`
- Declaration: `bool pc_debounce_edge_lockout(pc_debounce_edge_lockout_state *state, uint32_t now, uint32_t lockout, bool sample, bool *stable);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0184_debounce-edge-lockout_pc_debounce_edge_lockout.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_decay_step_i32`

- Header: `include/pc_decay_step_i32.h`
- Declaration: `int32_t pc_decay_step_i32(int32_t value, uint32_t decay_per_update);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/4587_decay-step-i32_pc_decay_step_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_dither_round_i32`

- Header: `include/pc_dither_round_i32.h`
- Declaration: `bool pc_dither_round_i32(int32_t value, int32_t step, uint32_t random_below_step, int32_t *rounded);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0071_dither-round-i32_pc_dither_round_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_doppler_frequency_q`

- Header: `include/pc_doppler_frequency_q.h`
- Declaration: `bool pc_doppler_frequency_q(int32_t velocity_q16_16_m_s, uint32_t carrier_khz, int32_t *doppler_hz);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3882_doppler-frequency-q_pc_doppler_frequency_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_doppler_velocity_q`

- Header: `include/pc_doppler_velocity_q.h`
- Declaration: `bool pc_doppler_velocity_q(int32_t doppler_hz, uint32_t carrier_khz, int64_t *velocity_q16_16_m_s);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3881_doppler-velocity-q_pc_doppler_velocity_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_encoder_quadrature_delta_i32`

- Header: `include/pc_encoder_quadrature_delta_i32.h`
- Declaration: `bool pc_encoder_quadrature_delta_i32(uint32_t previous_state, uint32_t current_state, int32_t *delta);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0348_encoder-quadrature-delta-i32_pc_encoder_quadrature_delta_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_envelope_attack_release_q`

- Header: `include/envelope_attack_release_q.h`
- Declaration: `bool pc_envelope_attack_release_q(int32_t sample, uint32_t attack_q16, uint32_t release_q16, pc_envelope_attack_release_q_state *state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0443_envelope-attack-release-q_pc_envelope_attack_release_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_chirp_linear_step_q`

- Header: `include/pc_chirp_linear_step_q.h`
- Declaration: `bool pc_experiment_chirp_linear_step_q(uint32_t *phase_q0_32, uint32_t *tuning_word_q0_32, int32_t slope_word_per_sample);`
- Header description: Advance phase by the old Q0.32 tuning word, then add signed slope to it. Both words wrap modulo 2^32. State pointers must be distinct/non-overlap.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0471_chirp-linear-step-q_pc_chirp_linear_step_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_chirp_log_step_q`

- Header: `include/pc_chirp_log_step_q.h`
- Declaration: `bool pc_experiment_chirp_log_step_q(uint32_t *phase_q0_32, uint32_t *tuning_word_q0_32, uint32_t multiplier_q1_31);`
- Header description: Advance phase by the old tuning word; scale tuning by a Q1.31 ratio. Rounded nearest-even. On output-range overflow neither state changes.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0472_chirp-log-step-q_pc_chirp_log_step_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_dft_bin_q`

- Header: `include/dft_bin_q.h`
- Declaration: `bool pc_experiment_dft_bin_q(const int16_t *samples, const int32_t *cos_q15, const int32_t *sin_q15, uint32_t count, int64_t *real_q30, int64_t *imag_q30);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0424_dft-bin-q_pc_dft_bin_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_fft_butterfly_q`

- Header: `include/fft_butterfly_q.h`
- Declaration: `bool pc_experiment_fft_butterfly_q(const pc_experiment_complex_q15 *a, const pc_experiment_complex_q15 *b, const pc_experiment_twiddle_q15 *w, pc_experiment_complex_wide_q15 *out_a, pc_experiment_complex_wide_q15 *out_b);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0429_fft-butterfly-q_pc_fft_butterfly_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_goertzel_mag_q`

- Header: `include/goertzel_mag_q.h`
- Declaration: `bool pc_experiment_goertzel_mag_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *magnitude_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0422_goertzel-mag-q_pc_goertzel_mag_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_goertzel_phase_q`

- Header: `include/goertzel_phase_q.h`
- Declaration: `bool pc_experiment_goertzel_phase_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *phase_q0_32);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0423_goertzel-phase-q_pc_goertzel_phase_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_goertzel_power_q`

- Header: `include/goertzel_power_q.h`
- Declaration: `bool pc_experiment_goertzel_power_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint64_t *power_q30);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0421_goertzel-power-q_pc_goertzel_power_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_hz_from_frequency_bin_q`

- Header: `include/hz_from_frequency_bin_q.h`
- Declaration: `bool pc_experiment_hz_from_frequency_bin_q(uint32_t bin,uint32_t sample_rate_hz,uint32_t transform_length,uint64_t *frequency_hz_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0432_hz-from-frequency-bin-q_pc_hz_from_frequency_bin_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_spectral_centroid_q`

- Header: `include/pc_spectral_centroid_q.h`
- Declaration: `bool pc_experiment_spectral_centroid_q(const uint32_t *weights,uint32_t count,uint32_t *centroid_bin_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0433_spectral-centroid-q_pc_spectral_centroid_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_spectral_flatness_q`

- Header: `include/pc_spectral_flatness_q.h`
- Declaration: `bool pc_experiment_spectral_flatness_q(const uint32_t *weights, uint32_t count, uint32_t *flatness_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0434_spectral-flatness-q_pc_spectral_flatness_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_spectral_rolloff_q`

- Header: `include/pc_spectral_rolloff_q.h`
- Declaration: `bool pc_experiment_spectral_rolloff_q(const uint32_t *weights, uint32_t count, uint32_t threshold_q16, uint32_t *rolloff_bin);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0435_spectral-rolloff-q_pc_spectral_rolloff_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_thd_estimate_q`

- Header: `include/pc_thd_estimate_q.h`
- Declaration: `bool pc_experiment_thd_estimate_q(const uint16_t *powers, uint32_t count, uint32_t *thd_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0440_thd-estimate-q_pc_thd_estimate_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_twiddle_q`

- Header: `include/pc_twiddle_q.h`
- Declaration: `bool pc_experiment_twiddle_q(uint32_t phase_q0_32, int32_t *cos_q15, int32_t *sin_q15);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0426_twiddle-q_pc_twiddle_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_experiment_wave_amplitude_scale_q`

- Header: `include/pc_wave_amplitude_scale_q.h`
- Declaration: `bool pc_experiment_wave_amplitude_scale_q(int32_t sample, int32_t gain_q16_16, int32_t *scaled_sample);`
- Header description: Multiply a same-scale signed waveform sample by signed Q16.16 gain. Round final value nearest-even; reject int32 output overflow atomically.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0476_wave-amplitude-scale-q_pc_wave_amplitude_scale_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fft_bitrev_pairs_u32`

- Header: `include/pc_fft_bitrev_pairs_u32.h`
- Declaration: `bool pc_fft_bitrev_pairs_u32(uint32_t size, uint32_t *pair_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3407_fft-bitrev-pairs-u32_pc_fft_bitrev_pairs_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fft_hz_bin_q`

- Header: `include/pc_fft_hz_bin_q.h`
- Declaration: `bool pc_fft_hz_bin_q(uint32_t frequency_hz, uint32_t sample_rate_hz, uint32_t transform_length, uint32_t *bin_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3412_fft-hz-bin-q_pc_fft_hz_bin_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fft_is_valid_size_u32`

- Header: `include/pc_fft_is_valid_size_u32.h`
- Declaration: `bool pc_fft_is_valid_size_u32(uint32_t size);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3401_fft-is-valid-size-u32_pc_fft_is_valid_size_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fft_log2_size_u32`

- Header: `include/pc_fft_log2_size_u32.h`
- Declaration: `bool pc_fft_log2_size_u32(uint32_t size, uint8_t *log2_size);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3402_fft-log2-size-u32_pc_fft_log2_size_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fft_real_bins_u32`

- Header: `include/pc_fft_real_bins_u32.h`
- Declaration: `bool pc_fft_real_bins_u32(uint32_t size, uint32_t *bin_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3410_fft-real-bins-u32_pc_fft_real_bins_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fft_total_butterflies_u32`

- Header: `include/pc_fft_total_butterflies_u32.h`
- Declaration: `bool pc_fft_total_butterflies_u32(uint32_t size, uint32_t *butterflies);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3405_fft-total-butterflies-u32_pc_fft_total_butterflies_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fir_gain_dc_q`

- Header: `include/roundmath/pc_fir_gain_dc_q.h`
- Declaration: `bool pc_fir_gain_dc_q(const int32_t *coefficients, uint32_t count, int64_t *gain_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3325_fir-normalize-dc-q_pc_fir_normalize_dc_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fir_nonzero_span_u32`

- Header: `include/pc_fir_nonzero_span_u32.h`
- Declaration: `bool pc_fir_nonzero_span_u32(const int32_t *coefficients, uint32_t count, uint32_t *start, uint32_t *span_length);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3339_fir-nonzero-span-u32_pc_fir_nonzero_span_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fir_normalize_dc_q`

- Header: `include/pc_fir_normalize_dc_q.h`
- Declaration: `bool pc_fir_normalize_dc_q(const int32_t *coefficients, uint32_t count, uint32_t fractional_bits, int32_t *normalized);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3325_fir-normalize-dc-q_pc_fir_normalize_dc_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_fir_sparse_count_u32`

- Header: `include/pc_fir_sparse_count_u32.h`
- Declaration: `bool pc_fir_sparse_count_u32(const int32_t *coefficients, uint32_t count, uint32_t *nonzero_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3338_fir-sparse-count-u32_pc_fir_sparse_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_first_difference_i32`

- Header: `include/pc_first_difference_i32.h`
- Declaration: `bool pc_first_difference_i32(const int32_t *samples, size_t sample_count, int32_t *differences, size_t difference_capacity);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1221_first-difference-i32_pc_first_difference_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_frequency_bin_error_q`

- Header: `include/pc_frequency_bin_error_q.h`
- Declaration: `bool pc_frequency_bin_error_q(uint32_t frequency_hz, uint32_t sample_rate_hz, uint32_t transform_length, int32_t *error_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1319_frequency-bin-error-q_pc_frequency_bin_error_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_iir_biquad_nyquist_q`

- Header: `include/pc_iir_biquad_nyquist_q.h`
- Declaration: `bool pc_iir_biquad_nyquist_q(int32_t b0_q, int32_t b1_q, int32_t b2_q, int32_t a0_q, int32_t a1_q, int32_t a2_q, unsigned fractional_bits, int32_t *gain_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3355_iir-biquad-nyquist-q_pc_iir_biquad_nyquist_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_iir_dc_gain_q`

- Header: `include/pc_iir_dc_gain_q.h`
- Declaration: `bool pc_iir_dc_gain_q(int32_t b0_q, int32_t b1_q, int32_t b2_q, int32_t a1_q, int32_t a2_q, unsigned fractional_bits, int32_t *gain_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3343_iir-dc-gain-q_pc_iir_dc_gain_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_iir_nyquist_gain_q`

- Header: `include/pc_iir_nyquist_gain_q.h`
- Declaration: `bool pc_iir_nyquist_gain_q(int32_t b0_q, int32_t b1_q, int32_t b2_q, int32_t a1_q, int32_t a2_q, unsigned fractional_bits, int32_t *gain_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3344_iir-nyquist-gain-q_pc_iir_nyquist_gain_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_lc_resonance_q`

- Header: `include/pc_lc_resonance_q.h`
- Declaration: `bool pc_lc_resonance_q(uint32_t inductance_mH, uint32_t capacitance_uF, uint32_t *frequency_hz_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1554_lc-resonance-q_pc_lc_resonance_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_led_fade_step_u8`

- Header: `include/pc_led_fade_step_u8.h`
- Declaration: `uint8_t pc_led_fade_step_u8(uint8_t current, uint8_t target, uint8_t step);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3606_led-fade-step-u8_pc_led_fade_step_u8.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_nco_frequency_word_u32`

- Header: `include/pc_nco_frequency_word_u32.h`
- Declaration: `bool pc_nco_frequency_word_u32(uint32_t frequency_hz,uint32_t sample_rate_hz,uint32_t *word);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0463_nco-frequency-word-u32_pc_nco_frequency_word_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pcm_clip_detect_i32_experiment`

- Header: `include/pc_pcm_clip_detect_i32.h`
- Declaration: `bool pc_pcm_clip_detect_i32_experiment(const int32_t *samples, uint32_t count, bool *rail_hit);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1565_pcm-clip-detect-i32_pc_pcm_clip_detect_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pcm_envelope_q_experiment`

- Header: `include/pc_pcm_envelope_q.h`
- Declaration: `bool pc_pcm_envelope_q_experiment(int32_t sample, uint32_t attack_alpha_q16, uint32_t release_alpha_q16, uint32_t *envelope);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1575_pcm-envelope-q_pc_pcm_envelope_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pcm_peak_to_peak_i32`

- Header: `include/pc_pcm_peak_to_peak_i32.h`
- Declaration: `bool pc_pcm_peak_to_peak_i32(const int32_t *samples, size_t count, uint32_t *span);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2584_noise-peak-to-peak-i32_pc_pcm_peak_to_peak_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_peak_prominence_i32`

- Header: `include/pc_peak_prominence_i32.h`
- Declaration: `bool pc_peak_prominence_i32(const int32_t *samples, size_t count, size_t peak_index, size_t max_radius, uint32_t *prominence);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2887_peak-prominence-i32_pc_peak_prominence_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_peak_sequence_count_u32`

- Header: `include/pc_peak_sequence_count_u32.h`
- Declaration: `bool pc_peak_sequence_count_u32(const int32_t *samples, size_t count, uint32_t *peak_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2893_peak-sequence-count-u32_pc_peak_sequence_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_peak_to_peak_running_i32_reset`

- Header: `include/pc_peak_to_peak_running_i32.h`
- Declaration: `void pc_peak_to_peak_running_i32_reset(pc_peak_to_peak_running_i32_state *state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2897_peak-to-peak-running-i32_pc_peak_to_peak_running_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_peak_to_peak_running_i32_update`

- Header: `include/pc_peak_to_peak_running_i32.h`
- Declaration: `bool pc_peak_to_peak_running_i32_update(pc_peak_to_peak_running_i32_state *state, int32_t sample, uint32_t *span);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2897_peak-to-peak-running-i32_pc_peak_to_peak_running_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_peak_width_u32`

- Header: `include/pc_peak_width_u32.h`
- Declaration: `bool pc_peak_width_u32(const int32_t *samples, size_t count, size_t peak_index, size_t max_radius, uint32_t *width_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2889_peak-width-u32_pc_peak_width_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_poly_sign_change_i32`

- Header: `include/pc_poly_sign_change_i32.h`
- Declaration: `bool pc_poly_sign_change_i32(int32_t a,int32_t b);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0895_poly-sign-change-i32_pc_poly_sign_change_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pulse_burst_detect_u32`

- Header: `include/pc_pulse_burst_detect_u32.h`
- Declaration: `bool pc_pulse_burst_detect_u32(pc_pulse_burst_state *state, uint32_t now, uint32_t window_ticks, uint32_t min_pulses, bool *burst);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0192_pulse-burst-detect-u32_pc_pulse_burst_detect_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pulse_max_width_u32`

- Header: `include/pc_pulse_max_width_u32.h`
- Declaration: `bool pc_pulse_max_width_u32(const uint32_t *widths, size_t count, uint32_t *maximum);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2950_pulse-max-width-u32_pc_pulse_max_width_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pulse_min_width_u32`

- Header: `include/pc_pulse_min_width_u32.h`
- Declaration: `bool pc_pulse_min_width_u32(const uint32_t *widths, size_t count, uint32_t *minimum);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2949_pulse-min-width-u32_pc_pulse_min_width_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pulse_train_count_u32`

- Header: `include/pc_pulse_train_count_u32.h`
- Declaration: `bool pc_pulse_train_count_u32(pc_pulse_train_state *state, uint32_t now, uint32_t max_gap, uint32_t *count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0193_pulse-train-count-u32_pc_pulse_train_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_radar_peak_interp_q`

- Header: `include/pc_radar_peak_interp_q.h`
- Declaration: `bool pc_radar_peak_interp_q(uint32_t left, uint32_t center, uint32_t right, int32_t *delta_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3888_radar-peak-interp-q_pc_radar_peak_interp_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rc_cutoff_q`

- Header: `include/pc_rc_cutoff_q.h`
- Declaration: `bool pc_rc_cutoff_q(uint32_t resistance_ohm, uint32_t capacitance_nf, uint32_t *cutoff_hz_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1551_rc-cutoff-q_pc_rc_cutoff_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_scalar_beta_filter_q`

- Header: `include/pc_scalar_beta_filter_q.h`
- Declaration: `bool pc_scalar_beta_filter_q(int32_t predicted_velocity_q16_16, int32_t predicted_position_q16_16, int32_t measured_position_q16_16, uint32_t beta_q16_16, uint32_t interval_q16_16,`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2830_scalar-beta-filter-q_pc_scalar_beta_filter_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_seq_window_contains_u16`

- Header: `include/pc_seq_window_contains_u16.h`
- Declaration: `bool pc_seq_window_contains_u16(uint16_t start, uint16_t index, uint16_t length, bool *contains);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0704_seq-window-contains-u16_pc_seq_window_contains_u16.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_seq_window_contains_u8`

- Header: `include/pc_seq_window_contains_u8.h`
- Declaration: `bool pc_seq_window_contains_u8(uint8_t start, uint8_t index, uint8_t length, bool *contains);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0714_seq-window-contains-u8_pc_seq_window_contains_u8.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signal_abs_mean_i32`

- Header: `include/pc_signal_abs_mean_i32.h`
- Declaration: `bool pc_signal_abs_mean_i32(const int32_t *samples, uint32_t count, uint32_t *mean);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0445_signal-abs-mean-i32_pc_signal_abs_mean_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signal_ac_rms_i32`

- Header: `include/pc_signal_ac_rms_i32.h`
- Declaration: `bool pc_signal_ac_rms_i32(const int16_t *samples,uint16_t count,uint32_t *rms);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0451_signal-ac-rms-i32_pc_signal_ac_rms_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signal_clearance_factor_q`

- Header: `include/pc_signal_clearance_factor_q.h`
- Declaration: `bool pc_signal_clearance_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0448_signal-clearance-factor-q_pc_signal_clearance_factor_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signal_clip_count_u32`

- Header: `include/pc_signal_clip_count_u32.h`
- Declaration: `bool pc_signal_clip_count_u32(const int32_t *samples,uint32_t count,uint32_t *clipped);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0456_signal-clip-count-u32_pc_signal_clip_count_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signal_dc_offset_i32`

- Header: `include/pc_signal_dc_offset_i32.h`
- Declaration: `bool pc_signal_dc_offset_i32(const int32_t *samples, uint32_t count, int32_t *offset);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0450_signal-dc-offset-i32_pc_signal_dc_offset_i32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signal_form_factor_q`

- Header: `include/pc_signal_form_factor_q.h`
- Declaration: `bool pc_signal_form_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0446_signal-form-factor-q_pc_signal_form_factor_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signal_impulse_factor_q`

- Header: `include/pc_signal_impulse_factor_q.h`
- Declaration: `bool pc_signal_impulse_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0447_signal-impulse-factor-q_pc_signal_impulse_factor_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signal_saturation_ratio_q`

- Header: `include/pc_signal_saturation_ratio_q.h`
- Declaration: `bool pc_signal_saturation_ratio_q(const int32_t *samples,uint32_t count,uint32_t *q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0457_signal-saturation-ratio-q_pc_signal_saturation_ratio_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_spectrum_peak_bin_u32`

- Header: `include/pc_spectrum_peak_bin_u32.h`
- Declaration: `bool pc_spectrum_peak_bin_u32(const uint32_t *bins, uint32_t count, uint32_t *peak_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3422_spectrum-peak-bin-u32_pc_spectrum_peak_bin_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_valley_prominence_i32`

- Header: `include/pc_valley_prominence_i32.h`
- Declaration: `bool pc_valley_prominence_i32(const int32_t *samples, size_t count, size_t valley_index, size_t max_radius, uint32_t *prominence);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2888_valley-prominence-i32_pc_valley_prominence_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_valley_sequence_count_u32`

- Header: `include/pc_valley_sequence_count_u32.h`
- Declaration: `bool pc_valley_sequence_count_u32(const int32_t *samples, size_t count, uint32_t *valley_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2894_valley-sequence-count-u32_pc_valley_sequence_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_valley_width_u32`

- Header: `include/pc_valley_width_u32.h`
- Declaration: `bool pc_valley_width_u32(const int32_t *samples, size_t count, size_t valley_index, size_t max_radius, uint32_t *width_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2890_valley-width-u32_pc_valley_width_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_vibration_crest_q`

- Header: `include/pc_vibration_crest_q.h`
- Declaration: `bool pc_vibration_crest_q(const int16_t *samples, uint16_t count, uint32_t *crest_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2604_vibration-crest-q_pc_vibration_crest_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_window_bartlett_q`

- Header: `include/pc_window_bartlett_q.h`
- Declaration: `bool pc_window_bartlett_q(uint32_t index, uint32_t length, uint8_t fractional_bits, int32_t *weight_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3362_window-bartlett-q_pc_window_bartlett_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_window_gain_coherent_q`

- Header: `include/pc_window_gain_coherent_q.h`
- Declaration: `bool pc_window_gain_coherent_q(const int32_t *weights_q, size_t count, int32_t *gain_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3371_window-gain-coherent-q_pc_window_gain_coherent_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_window_sum_q`

- Header: `include/pc_window_sum_q.h`
- Declaration: `bool pc_window_sum_q(const int32_t *weights_q, size_t count, int64_t *sum_q);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3375_window-sum-q_pc_window_sum_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

## Declarations not implemented in this project

These headers are retained as dependency or provenance artifacts. They are not counted as this project's callable API until a corresponding implementation is included and linked.

- `pc_edge_frequency_q` — `include/roundmath/edge_frequency_q.h`; no definition found under this project's `src/`.
