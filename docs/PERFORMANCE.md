# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; test checks retained.
- Hardware test programs: 69/69 passed.
- Validation application image: 286,688 bytes, including ESP-IDF runtime and validation harness; this is not isolated Signova library size.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM and stack usage: NOT MEASURED.
- Main-task stack configured at 24,576 bytes; this is not measured consumption or a proven bound.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **23601 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `78` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `signova_ac_dc_offset_q15` | 1 | 1736 | 1736 | 1736 |
| `signova_ac_form_factor_q` | 1 | 5779 | 5779 | 5779 |
| `signova_ac_peak_q15` | 1 | 2449 | 2449 | 2449 |
| `signova_amplitude_modulation_depth_q16_16` | 1 | 1206 | 1206 | 1206 |
| `signova_boxcar_filter_i32` | 8 | 398 | 43 | 2047 |
| `signova_chirp_linear_step_q` | 1000000 | 52 | 52 | 1478 |
| `signova_chirp_log_step_q` | 1000001 | 67 | 61 | 1495 |
| `signova_dds_freq_to_step_u32` | 1 | 1106 | 1106 | 1106 |
| `signova_dds_step_to_freq_q` | 1 | 626 | 626 | 626 |
| `signova_debounce_edge_lockout` | 9 | 202 | 44 | 1329 |
| `signova_decay_step_i32` | 100006 | 44 | 42 | 1422 |
| `signova_dft_bin_q` | 8 | 609 | 50 | 2203 |
| `signova_dither_round_i32` | 10 | 310 | 45 | 1614 |
| `signova_doppler_frequency_q` | 1 | 1684 | 1684 | 1684 |
| `signova_doppler_velocity_q` | 1 | 2015 | 2015 | 2015 |
| `signova_encoder_quadrature_delta_i32` | 1000019 | 54 | 44 | 1559 |
| `signova_envelope_attack_release_q` | 13 | 339 | 46 | 1269 |
| `signova_fft_bitrev_pairs_u32` | 1 | 1137 | 1137 | 1137 |
| `signova_fft_butterfly_q` | 100012 | 513 | 45 | 3465 |
| `signova_fft_hz_bin_q` | 1 | 2388 | 2388 | 2388 |
| `signova_fft_is_valid_size_u32` | 1 | 299 | 299 | 299 |
| `signova_fft_log2_size_u32` | 1 | 745 | 745 | 745 |
| `signova_fft_real_bins_u32` | 1 | 691 | 691 | 691 |
| `signova_fft_total_butterflies_u32` | 1 | 767 | 767 | 767 |
| `signova_fir_nonzero_span_u32` | 200008 | 669 | 44 | 2653 |
| `signova_fir_normalize_dc_q` | 14 | 3085 | 40 | 9431 |
| `signova_fir_sparse_count_u32` | 200006 | 567 | 43 | 2455 |
| `signova_first_difference_i32` | 100008 | 135 | 41 | 1534 |
| `signova_frequency_bin_error_q` | 20 | 414 | 44 | 2672 |
| `signova_goertzel_mag_q` | 7 | 1693 | 40 | 8287 |
| `signova_goertzel_phase_q` | 8 | 1346 | 41 | 8042 |
| `signova_goertzel_power_q` | 16 | 891 | 46 | 8275 |
| `signova_hz_from_frequency_bin_q` | 10 | 403 | 42 | 1942 |
| `signova_iir_biquad_nyquist_q` | 12 | 1235 | 47 | 5492 |
| `signova_iir_dc_gain_q` | 13 | 1337 | 42 | 5686 |
| `signova_iir_nyquist_gain_q` | 12 | 1294 | 41 | 5622 |
| `signova_lc_resonance_q` | 3 | 416 | 46 | 1156 |
| `signova_led_fade_step_u8` | 16877471 | 41 | 39 | 1512 |
| `signova_nco_frequency_word_u32` | 100009 | 237 | 35 | 1690 |
| `signova_pcm_clip_detect_i32` | 3 | 247 | 46 | 649 |
| `signova_pcm_envelope_q` | 2001004 | 80 | 45 | 1550 |
| `signova_pcm_peak_to_peak_i32` | 6 | 177 | 42 | 800 |
| `signova_peak_prominence_i32` | 100004 | 89 | 47 | 1751 |
| `signova_peak_sequence_count_u32` | 2 | 481 | 50 | 912 |
| `signova_peak_to_peak_running_i32_reset` | 2 | 259 | 39 | 479 |
| `signova_peak_to_peak_running_i32_update` | 2 | 344 | 65 | 623 |
| `signova_peak_width_u32` | 2 | 4311 | 56 | 8567 |
| `signova_poly_sign_change_i32` | 565538 | 39 | 39 | 1474 |
| `signova_pulse_burst_detect_u32` | 17 | 151 | 43 | 1142 |
| `signova_pulse_max_width_u32` | 1 | 648 | 648 | 648 |
| `signova_pulse_min_width_u32` | 1 | 835 | 835 | 835 |
| `signova_pulse_train_count_u32` | 12 | 134 | 43 | 963 |
| `signova_radar_peak_interp_q` | 1 | 1779 | 1779 | 1779 |
| `signova_rc_cutoff_q` | 3 | 280 | 46 | 749 |
| `signova_scalar_beta_filter_q` | 10 | 413 | 47 | 2341 |
| `signova_seq_window_contains_u16` | 8388611 | 43 | 36 | 1512 |
| `signova_seq_window_contains_u8` | 16777216 | 40 | 37 | 1512 |
| `signova_signal_abs_mean_i32` | 100008 | 307 | 42 | 1787 |
| `signova_signal_ac_rms_i32` | 100006 | 2902 | 45 | 6428 |
| `signova_signal_clearance_factor_q` | 100006 | 28063 | 54 | 56355 |
| `signova_signal_clip_count_u32` | 100005 | 1338 | 36 | 3986 |
| `signova_signal_dc_offset_i32` | 100008 | 1436 | 43 | 3921 |
| `signova_signal_form_factor_q` | 100006 | 3410 | 48 | 6730 |
| `signova_signal_impulse_factor_q` | 100006 | 1306 | 47 | 3812 |
| `signova_signal_saturation_ratio_q` | 100005 | 1517 | 42 | 4171 |
| `signova_spectral_centroid_q` | 11 | 817 | 43 | 4354 |
| `signova_spectral_flatness_q` | 11 | 9359 | 40 | 61252 |
| `signova_spectral_rolloff_q` | 14 | 669 | 43 | 6212 |
| `signova_spectrum_peak_bin_u32` | 1 | 623 | 623 | 623 |
| `signova_thd_estimate_q` | 11 | 936 | 44 | 3946 |
| `signova_twiddle_q` | 6 | 398 | 45 | 2098 |
| `signova_valley_prominence_i32` | 100003 | 89 | 48 | 1827 |
| `signova_valley_sequence_count_u32` | 2 | 478 | 50 | 906 |
| `signova_valley_width_u32` | 2 | 4542 | 56 | 9029 |
| `signova_vibration_crest_q` | 9 | 4485 | 47 | 12653 |
| `signova_wave_amplitude_scale_q` | 6 | 232 | 36 | 1096 |
| `signova_window_bartlett_q` | 13 | 285 | 47 | 2089 |
| `signova_window_gain_coherent_q` | 3 | 352 | 46 | 963 |
| `signova_window_sum_q` | 3 | 284 | 42 | 767 |
