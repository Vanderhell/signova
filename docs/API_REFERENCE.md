# Signova API Reference

Signova exposes **79 callable C functions** across 78 operation headers. The aggregate `<signova/signova.h>` includes all operations.

The signature lines and any adjacent contract comments are transcribed from the public headers. Short purpose summaries may restate the operation name and representation; they do not add guarantees. Where a header does not specify a range, rounding rule, aliasing rule, or failure guarantee, no additional guarantee is implied. Several mathematical contracts still need a complete independent review; see [Audit](AUDIT.md).

## `signova_ac_dc_offset_q15`

Header: `<signova/signova_ac_dc_offset_q15.h>`

```c
bool signova_ac_dc_offset_q15(const int16_t *samples, uint16_t count, int32_t *offset_q15);
```

Operation: Computes the mean signed offset of a bounded Q15 sample window. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_ac_form_factor_q`

Header: `<signova/signova_ac_form_factor_q.h>`

```c
bool signova_ac_form_factor_q(const int16_t *samples, uint16_t count, uint32_t *out_q16);
```

Operation: Computes the ratio of RMS magnitude to mean absolute magnitude in Q16 output. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_ac_peak_q15`

Header: `<signova/signova_ac_peak_q15.h>`

```c
bool signova_ac_peak_q15(const int16_t *samples, uint16_t count, uint32_t *peak_q15);
```

Operation: Finds the maximum absolute sample magnitude in a signed PCM16 window. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_amplitude_modulation_depth_q16_16`

Header: `<signova/signova_amplitude_modulation_depth_q16_16.h>`

```c
bool signova_amplitude_modulation_depth_q16_16(uint32_t low, uint32_t high, uint32_t *depth_q16_16);
```

Operation: amplitude modulation depth Q16.16. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_boxcar_filter_i32`

Header: `<signova/signova_boxcar_filter_i32.h>`

```c
bool signova_boxcar_filter_i32(const int32_t *samples, uint8_t count, int32_t *output);
```

Operation: boxcar filter I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_chirp_linear_step_q`

Header: `<signova/signova_chirp_linear_step_q.h>`

```c
bool signova_chirp_linear_step_q(uint32_t *phase_q0_32, uint32_t *tuning_word_q0_32, int32_t slope_word_per_sample);
```

Operation: Advances a phase accumulator and tuning word for a linear-frequency chirp. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_chirp_log_step_q`

Header: `<signova/signova_chirp_log_step_q.h>`

```c
bool signova_chirp_log_step_q(uint32_t *phase_q0_32, uint32_t *tuning_word_q0_32, uint32_t multiplier_q1_31);
```

Operation: Advances a phase accumulator and tuning word for a multiplicative-frequency chirp. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_dds_freq_to_step_u32`

Header: `<signova/signova_dds_freq_to_step_u32.h>`

```c
bool signova_dds_freq_to_step_u32(uint32_t frequency_hz, uint32_t sample_rate_hz, uint32_t *step);
```

Operation: dds freq to step U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_dds_step_to_freq_q`

Header: `<signova/signova_dds_step_to_freq_q.h>`

```c
bool signova_dds_step_to_freq_q(uint32_t step_q0_32, uint32_t sample_rate_hz, uint32_t *frequency_q16);
```

Operation: dds step to freq q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_debounce_edge_lockout`

Header: `<signova/signova_debounce_edge_lockout.h>`

```c
bool signova_debounce_edge_lockout(signova_debounce_edge_lockout_state *state, uint32_t now, uint32_t lockout, bool sample, bool *stable);
```

Operation: debounce edge lockout. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_decay_step_i32`

Header: `<signova/signova_decay_step_i32.h>`

```c
int32_t signova_decay_step_i32(int32_t value, uint32_t decay_per_update);
```

Operation: decay step I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_dft_bin_q`

Header: `<signova/signova_dft_bin_q.h>`

```c
bool signova_dft_bin_q(const int16_t *samples, const int32_t *cos_q15, const int32_t *sin_q15, uint32_t count, int64_t *real_q30, int64_t *imag_q30);
```

Operation: Computes one DFT bin from sample and Q15 sine/cosine tables. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_dither_round_i32`

Header: `<signova/signova_dither_round_i32.h>`

```c
bool signova_dither_round_i32(int32_t value, int32_t step, uint32_t random_below_step, int32_t *rounded);
```

Operation: dither round I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_doppler_frequency_q`

Header: `<signova/signova_doppler_frequency_q.h>`

```c
bool signova_doppler_frequency_q(int32_t velocity_q16_16_m_s, uint32_t carrier_khz, int32_t *doppler_hz);
```

Operation: doppler frequency q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_doppler_velocity_q`

Header: `<signova/signova_doppler_velocity_q.h>`

```c
bool signova_doppler_velocity_q(int32_t doppler_hz, uint32_t carrier_khz, int64_t *velocity_q16_16_m_s);
```

Operation: doppler velocity q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_encoder_quadrature_delta_i32`

Header: `<signova/signova_encoder_quadrature_delta_i32.h>`

```c
bool signova_encoder_quadrature_delta_i32(uint32_t previous_state, uint32_t current_state, int32_t *delta);
```

Operation: encoder quadrature delta I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_envelope_attack_release_q`

Header: `<signova/signova_envelope_attack_release_q.h>`

```c
bool signova_envelope_attack_release_q(int32_t sample, uint32_t attack_q16, uint32_t release_q16, signova_envelope_attack_release_q_state *state);
```

Operation: envelope attack release q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fft_bitrev_pairs_u32`

Header: `<signova/signova_fft_bitrev_pairs_u32.h>`

```c
bool signova_fft_bitrev_pairs_u32(uint32_t size, uint32_t *pair_count);
```

Operation: fft bitrev pairs U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fft_butterfly_q`

Header: `<signova/signova_fft_butterfly_q.h>`

```c
bool signova_fft_butterfly_q(const signova_complex_q15 *a, const signova_complex_q15 *b, const signova_twiddle_q15 *w, signova_complex_wide_q15 *out_a, signova_complex_wide_q15 *out_b);
```

Operation: Computes one fixed-point complex FFT butterfly using caller-provided twiddle data. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fft_hz_bin_q`

Header: `<signova/signova_fft_hz_bin_q.h>`

```c
bool signova_fft_hz_bin_q(uint32_t frequency_hz, uint32_t sample_rate_hz, uint32_t transform_length, uint32_t *bin_q16);
```

Operation: fft hz bin q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fft_is_valid_size_u32`

Header: `<signova/signova_fft_is_valid_size_u32.h>`

```c
bool signova_fft_is_valid_size_u32(uint32_t size);
```

Operation: fft is valid size U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fft_log2_size_u32`

Header: `<signova/signova_fft_log2_size_u32.h>`

```c
bool signova_fft_log2_size_u32(uint32_t size, uint8_t *log2_size);
```

Operation: fft log2 size U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fft_real_bins_u32`

Header: `<signova/signova_fft_real_bins_u32.h>`

```c
bool signova_fft_real_bins_u32(uint32_t size, uint32_t *bin_count);
```

Operation: fft real bins U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fft_total_butterflies_u32`

Header: `<signova/signova_fft_total_butterflies_u32.h>`

```c
bool signova_fft_total_butterflies_u32(uint32_t size, uint32_t *butterflies);
```

Operation: fft total butterflies U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fir_nonzero_span_u32`

Header: `<signova/signova_fir_nonzero_span_u32.h>`

```c
bool signova_fir_nonzero_span_u32(const int32_t *coefficients, uint32_t count, uint32_t *start, uint32_t *span_length);
```

Operation: fir nonzero span U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_fir_normalize_dc_q`

Header: `<signova/signova_fir_normalize_dc_q.h>`

```c
bool signova_fir_normalize_dc_q(const int32_t *coefficients, uint32_t count, uint32_t fractional_bits, int32_t *normalized);
```

Operation: fir normalize dc q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

Direct tests: `tests/fir_normalize_dc_q_test_normalize.c` covers positive and negative coefficients, nearest-even ties, in-place aliasing, exact signed limits, overflow, zero sum, invalid fractional bits, null pointers, and failure preservation. `tests/fir_normalize_dc_q_differential.c` compares 200,000 fixed-seed inputs with an exact `__int128` rational oracle where supported. GCC Debug/Release ran both tests; MSVC and ClangCL Debug/Release ran the portable direct test.

## `signova_fir_sparse_count_u32`

Header: `<signova/signova_fir_sparse_count_u32.h>`

```c
bool signova_fir_sparse_count_u32(const int32_t *coefficients, uint32_t count, uint32_t *nonzero_count);
```

Operation: fir sparse count U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_first_difference_i32`

Header: `<signova/signova_first_difference_i32.h>`

```c
bool signova_first_difference_i32(const int32_t *samples, size_t sample_count, int32_t *differences, size_t difference_capacity);
```

Operation: writes `differences[i] = samples[i + 1] - samples[i]` for each adjacent pair. For `sample_count < 2`, succeeds without requiring buffers or writing elements. Otherwise both buffers must be non-NULL and `difference_capacity >= sample_count - 1`; every difference must fit int32. Invalid buffers, insufficient capacity or any unrepresentable difference fail before modifying the output. Direct test: `tests/first_difference_i32_contract.c` covers signed limits, capacity/null failures and 100,000 fixed-seed blocks against widened int64 subtraction, including the telescoping-sum invariant.

## `signova_frequency_bin_error_q`

Header: `<signova/signova_frequency_bin_error_q.h>`

```c
bool signova_frequency_bin_error_q(uint32_t frequency_hz, uint32_t sample_rate_hz, uint32_t transform_length, int32_t *error_q16);
```

Operation: frequency bin error q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_goertzel_mag_q`

Header: `<signova/signova_goertzel_mag_q.h>`

```c
bool signova_goertzel_mag_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *magnitude_q15);
```

Operation: Computes the magnitude estimate for one Goertzel frequency bin. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_goertzel_phase_q`

Header: `<signova/signova_goertzel_phase_q.h>`

```c
bool signova_goertzel_phase_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint32_t *phase_q0_32);
```

Operation: Computes the phase estimate for one Goertzel frequency bin. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_goertzel_power_q`

Header: `<signova/signova_goertzel_power_q.h>`

```c
bool signova_goertzel_power_q(const int16_t *samples, uint32_t count, int32_t coeff_q14, uint64_t *power_q30);
```

Operation: Computes the power estimate for one Goertzel frequency bin. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_hz_from_frequency_bin_q`

Header: `<signova/signova_hz_from_frequency_bin_q.h>`

```c
bool signova_hz_from_frequency_bin_q(uint32_t bin,uint32_t sample_rate_hz,uint32_t transform_length,uint64_t *frequency_hz_q16);
```

Operation: Converts a discrete frequency-bin index to Q16.16 hertz. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_iir_biquad_nyquist_q`

Header: `<signova/signova_iir_biquad_nyquist_q.h>`

```c
bool signova_iir_biquad_nyquist_q(int32_t b0_q, int32_t b1_q, int32_t b2_q, int32_t a0_q, int32_t a1_q, int32_t a2_q, unsigned fractional_bits, int32_t *gain_q);
```

Operation: iir biquad nyquist q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_iir_dc_gain_q`

Header: `<signova/signova_iir_dc_gain_q.h>`

```c
bool signova_iir_dc_gain_q(int32_t b0_q, int32_t b1_q, int32_t b2_q, int32_t a1_q, int32_t a2_q, unsigned fractional_bits, int32_t *gain_q);
```

Operation: iir dc gain q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_iir_nyquist_gain_q`

Header: `<signova/signova_iir_nyquist_gain_q.h>`

```c
bool signova_iir_nyquist_gain_q(int32_t b0_q, int32_t b1_q, int32_t b2_q, int32_t a1_q, int32_t a2_q, unsigned fractional_bits, int32_t *gain_q);
```

Operation: iir nyquist gain q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_lc_resonance_q`

Header: `<signova/signova_lc_resonance_q.h>`

```c
bool signova_lc_resonance_q(uint32_t inductance_mH, uint32_t capacitance_uF, uint32_t *frequency_hz_q16_16);
```

Operation: lc resonance q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_led_fade_step_u8`

Header: `<signova/signova_led_fade_step_u8.h>`

```c
uint8_t signova_led_fade_step_u8(uint8_t current, uint8_t target, uint8_t step);
```

Operation: led fade step u8. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_nco_frequency_word_u32`

Header: `<signova/signova_nco_frequency_word_u32.h>`

```c
bool signova_nco_frequency_word_u32(uint32_t frequency_hz,uint32_t sample_rate_hz,uint32_t *word);
```

Operation: nco frequency word U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_pcm_clip_detect_i32`

Header: `<signova/signova_pcm_clip_detect_i32.h>`

```c
bool signova_pcm_clip_detect_i32(const int32_t *samples, uint32_t count, bool *rail_hit);
```

Operation: Detects clipped samples in a signed 32-bit PCM window. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_pcm_envelope_q`

Header: `<signova/signova_pcm_envelope_q.h>`

```c
bool signova_pcm_envelope_q(int32_t sample, uint32_t attack_alpha_q16, uint32_t release_alpha_q16, uint32_t *envelope);
```

Operation: Updates a fixed-point signal envelope using attack and release coefficients. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_pcm_peak_to_peak_i32`

Header: `<signova/signova_pcm_peak_to_peak_i32.h>`

```c
bool signova_pcm_peak_to_peak_i32(const int32_t *samples, size_t count, uint32_t *span);
```

Operation: pcm peak to peak I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_peak_prominence_i32`

Header: `<signova/signova_peak_prominence_i32.h>`

```c
bool signova_peak_prominence_i32(const int32_t *samples, size_t count, size_t peak_index, size_t max_radius, uint32_t *prominence);
```

Operation: peak prominence I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_peak_sequence_count_u32`

Header: `<signova/signova_peak_sequence_count_u32.h>`

```c
bool signova_peak_sequence_count_u32(const int32_t *samples, size_t count, uint32_t *peak_count);
```

Operation: peak sequence count U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_peak_to_peak_running_i32_reset`

Header: `<signova/signova_peak_to_peak_running_i32.h>`

```c
void signova_peak_to_peak_running_i32_reset(signova_peak_to_peak_running_i32_state *state);
```

Operation: peak to peak running I32 reset. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_peak_to_peak_running_i32_update`

Header: `<signova/signova_peak_to_peak_running_i32.h>`

```c
bool signova_peak_to_peak_running_i32_update(signova_peak_to_peak_running_i32_state *state, int32_t sample, uint32_t *span);
```

Operation: peak to peak running I32 update. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_peak_width_u32`

Header: `<signova/signova_peak_width_u32.h>`

```c
bool signova_peak_width_u32(const int32_t *samples, size_t count, size_t peak_index, size_t max_radius, uint32_t *width_q16_16);
```

Operation: peak width U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_poly_sign_change_i32`

Header: `<signova/signova_poly_sign_change_i32.h>`

```c
bool signova_poly_sign_change_i32(int32_t a,int32_t b);
```

Operation: poly sign change I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_pulse_burst_detect_u32`

Header: `<signova/signova_pulse_burst_detect_u32.h>`

```c
bool signova_pulse_burst_detect_u32(signova_pulse_burst_state *state, uint32_t now, uint32_t window_ticks, uint32_t min_pulses, bool *burst);
```

Operation: pulse burst detect U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_pulse_max_width_u32`

Header: `<signova/signova_pulse_max_width_u32.h>`

```c
bool signova_pulse_max_width_u32(const uint32_t *widths, size_t count, uint32_t *maximum);
```

Operation: pulse max width U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_pulse_min_width_u32`

Header: `<signova/signova_pulse_min_width_u32.h>`

```c
bool signova_pulse_min_width_u32(const uint32_t *widths, size_t count, uint32_t *minimum);
```

Operation: pulse min width U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_pulse_train_count_u32`

Header: `<signova/signova_pulse_train_count_u32.h>`

```c
bool signova_pulse_train_count_u32(signova_pulse_train_state *state, uint32_t now, uint32_t max_gap, uint32_t *count);
```

Operation: pulse train count U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_radar_peak_interp_q`

Header: `<signova/signova_radar_peak_interp_q.h>`

```c
bool signova_radar_peak_interp_q(uint32_t left, uint32_t center, uint32_t right, int32_t *delta_q16_16);
```

Operation: radar peak interp q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_rc_cutoff_q`

Header: `<signova/signova_rc_cutoff_q.h>`

```c
bool signova_rc_cutoff_q(uint32_t resistance_ohm, uint32_t capacitance_nf, uint32_t *cutoff_hz_q16_16);
```

Operation: rc cutoff q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_scalar_beta_filter_q`

Header: `<signova/signova_scalar_beta_filter_q.h>`

```c
bool signova_scalar_beta_filter_q(int32_t predicted_velocity_q16_16, int32_t predicted_position_q16_16, int32_t measured_position_q16_16, uint32_t beta_q16_16, uint32_t interval_q16_16, int32_t *updated_velocity_q16_16);
```

Operation: scalar beta filter q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_seq_window_contains_u16`

Header: `<signova/signova_seq_window_contains_u16.h>`

```c
bool signova_seq_window_contains_u16(uint16_t start, uint16_t index, uint16_t length, bool *contains);
```

Operation: seq window contains u16. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_seq_window_contains_u8`

Header: `<signova/signova_seq_window_contains_u8.h>`

```c
bool signova_seq_window_contains_u8(uint8_t start, uint8_t index, uint8_t length, bool *contains);
```

Operation: seq window contains u8. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_signal_abs_mean_i32`

Header: `<signova/signova_signal_abs_mean_i32.h>`

```c
bool signova_signal_abs_mean_i32(const int32_t *samples, uint32_t count, uint32_t *mean);
```

Operation: signal abs mean I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

Direct test: `tests/signal_abs_mean_differential.c` covers INT32_MIN/INT32_MAX, zero and nearest-even midpoint cases, invalid input/output preservation, and 100,000 fixed-seed full-width blocks of 1–16 samples against an independent widened absolute-sum reference. GCC, MSVC and ClangCL Debug/Release targeted CTests passed.

## `signova_signal_ac_rms_i32`

Header: `<signova/signova_signal_ac_rms_i32.h>`

```c
bool signova_signal_ac_rms_i32(const int16_t *samples,uint16_t count,uint32_t *rms);
```

Operation: signal ac rms I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_signal_clearance_factor_q`

Header: `<signova/signova_signal_clearance_factor_q.h>`

```c
bool signova_signal_clearance_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);
```

Operation: signal clearance factor q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_signal_clip_count_u32`

Header: `<signova/signova_signal_clip_count_u32.h>`

```c
bool signova_signal_clip_count_u32(const int32_t *samples,uint32_t count,uint32_t *clipped);
```

Operation: signal clip count U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_signal_dc_offset_i32`

Header: `<signova/signova_signal_dc_offset_i32.h>`

```c
bool signova_signal_dc_offset_i32(const int32_t *samples, uint32_t count, int32_t *offset);
```

Operation: signal dc offset I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_signal_form_factor_q`

Header: `<signova/signova_signal_form_factor_q.h>`

```c
bool signova_signal_form_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);
```

Operation: signal form factor q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_signal_impulse_factor_q`

Header: `<signova/signova_signal_impulse_factor_q.h>`

```c
bool signova_signal_impulse_factor_q(const int16_t *samples, uint16_t count, uint32_t *q16_16);
```

Operation: signal impulse factor q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_signal_saturation_ratio_q`

Header: `<signova/signova_signal_saturation_ratio_q.h>`

```c
bool signova_signal_saturation_ratio_q(const int32_t *samples,uint32_t count,uint32_t *q16_16);
```

Operation: signal saturation ratio q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_spectral_centroid_q`

Header: `<signova/signova_spectral_centroid_q.h>`

```c
bool signova_spectral_centroid_q(const uint32_t *weights,uint32_t count,uint32_t *centroid_bin_q16);
```

Operation: Computes the weighted spectral centroid in Q16.16 bin units. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_spectral_flatness_q`

Header: `<signova/signova_spectral_flatness_q.h>`

```c
bool signova_spectral_flatness_q(const uint32_t *weights, uint32_t count, uint32_t *flatness_q16);
```

Operation: Computes a fixed-point spectral flatness measure. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_spectral_rolloff_q`

Header: `<signova/signova_spectral_rolloff_q.h>`

```c
bool signova_spectral_rolloff_q(const uint32_t *weights, uint32_t count, uint32_t threshold_q16, uint32_t *rolloff_bin);
```

Operation: Finds the bin containing the requested cumulative spectral-energy fraction. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_spectrum_peak_bin_u32`

Header: `<signova/signova_spectrum_peak_bin_u32.h>`

```c
bool signova_spectrum_peak_bin_u32(const uint32_t *bins, uint32_t count, uint32_t *peak_index);
```

Operation: spectrum peak bin U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_thd_estimate_q`

Header: `<signova/signova_thd_estimate_q.h>`

```c
bool signova_thd_estimate_q(const uint16_t *powers, uint32_t count, uint32_t *thd_q16);
```

Operation: Estimates total harmonic distortion from fundamental and harmonic powers. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_twiddle_q`

Header: `<signova/signova_twiddle_q.h>`

```c
bool signova_twiddle_q(uint32_t phase_q0_32, int32_t *cos_q15, int32_t *sin_q15);
```

Operation: Produces Q15 cosine and sine values for a Q0.32 turn phase. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_valley_prominence_i32`

Header: `<signova/signova_valley_prominence_i32.h>`

```c
bool signova_valley_prominence_i32(const int32_t *samples, size_t count, size_t valley_index, size_t max_radius, uint32_t *prominence);
```

Operation: valley prominence I32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_valley_sequence_count_u32`

Header: `<signova/signova_valley_sequence_count_u32.h>`

```c
bool signova_valley_sequence_count_u32(const int32_t *samples, size_t count, uint32_t *valley_count);
```

Operation: valley sequence count U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_valley_width_u32`

Header: `<signova/signova_valley_width_u32.h>`

```c
bool signova_valley_width_u32(const int32_t *samples, size_t count, size_t valley_index, size_t max_radius, uint32_t *width_q16_16);
```

Operation: valley width U32. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_vibration_crest_q`

Header: `<signova/signova_vibration_crest_q.h>`

```c
bool signova_vibration_crest_q(const int16_t *samples, uint16_t count, uint32_t *crest_q16_16);
```

Operation: vibration crest q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_wave_amplitude_scale_q`

Header: `<signova/signova_wave_amplitude_scale_q.h>`

```c
bool signova_wave_amplitude_scale_q(int32_t sample, int32_t gain_q16_16, int32_t *scaled_sample);
```

Operation: Scales a signed sample by a fixed-point amplitude factor. Input/output units and representation are indicated by the parameter names and integer-width suffixes. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_window_bartlett_q`

Header: `<signova/signova_window_bartlett_q.h>`

```c
bool signova_window_bartlett_q(uint32_t index, uint32_t length, uint8_t fractional_bits, int32_t *weight_q);
```

Operation: window bartlett q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_window_gain_coherent_q`

Header: `<signova/signova_window_gain_coherent_q.h>`

```c
bool signova_window_gain_coherent_q(const int32_t *weights_q, size_t count, int32_t *gain_q);
```

Operation: window gain coherent q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.

## `signova_window_sum_q`

Header: `<signova/signova_window_sum_q.h>`

```c
bool signova_window_sum_q(const int32_t *weights_q, size_t count, int64_t *sum_q);
```

Operation: window sum q. Input/output units and representation are indicated by the parameter names and integer-width suffixes.
