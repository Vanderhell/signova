set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/boxcar_filter_i32_test_boxcar.c"
"${ROOT}/tests/chirp_linear_step_q_test_chirp_linear.c"
"${ROOT}/tests/chirp_log_step_q_test_chirp_log.c"
"${ROOT}/tests/clip_saturation_differential.c"
"${ROOT}/tests/debounce_edge_lockout_test.c"
"${ROOT}/tests/decay_step_i32_test_decay_step.c"
"${ROOT}/tests/dft_bin_q_test_dft_bin_q.c"
"${ROOT}/tests/direct_coverage_gaps.c"
"${ROOT}/tests/dither_round_i32_test_basic.c"
"${ROOT}/tests/encoder_quadrature_delta_i32_test.c"
"${ROOT}/tests/envelope_attack_release_q_test_driver.c"
"${ROOT}/tests/envelope_attack_release_q_test_envelope_attack_release_q.c"
"${ROOT}/tests/fft_butterfly_differential.c"
"${ROOT}/tests/fft_butterfly_q_test_fft_butterfly_q.c"
"${ROOT}/tests/first_difference_i32_contract.c"
"${ROOT}/tests/fir_nonzero_span_u32_differential.c"
"${ROOT}/tests/fir_nonzero_span_u32_test_check.c"
"${ROOT}/tests/fir_normalize_dc_q_test_normalize.c"
"${ROOT}/tests/fir_sparse_count_u32_differential.c"
"${ROOT}/tests/fir_sparse_count_u32_test_check.c"
"${ROOT}/tests/frequency_bin_error_q_test_bin_error_q.c"
"${ROOT}/tests/goertzel_mag_q_test_goertzel_mag_q.c"
"${ROOT}/tests/goertzel_phase_q_test_goertzel_phase_q.c"
"${ROOT}/tests/goertzel_power_q_test_goertzel_power_q.c"
"${ROOT}/tests/hz_from_frequency_bin_q_test_hz_from_frequency_bin_q.c"
"${ROOT}/tests/iir_biquad_nyquist_q_test_check.c"
"${ROOT}/tests/iir_dc_gain_q_test_check.c"
"${ROOT}/tests/iir_nyquist_gain_q_test_check.c"
"${ROOT}/tests/lc_resonance_q_test.c"
"${ROOT}/tests/led_fade_step_u8_test_exhaustive.c"
"${ROOT}/tests/led_fade_step_u8_test_long_run.c"
"${ROOT}/tests/nco_frequency_word_differential.c"
"${ROOT}/tests/noise_peak_to_peak_i32_test_basic.c"
"${ROOT}/tests/pcm_clip_detect_i32_test.c"
"${ROOT}/tests/pcm_envelope_q_differential_test.c"
"${ROOT}/tests/pcm_envelope_q_longrun_test.c"
"${ROOT}/tests/peak_prominence_i32_sanitizer_smoke.c"
"${ROOT}/tests/peak_sequence_count_u32_sanitizer_smoke.c"
"${ROOT}/tests/peak_to_peak_running_i32_sanitizer_smoke.c"
"${ROOT}/tests/peak_width_u32_sanitizer_smoke.c"
"${ROOT}/tests/poly_sign_change_i32_test.c"
"${ROOT}/tests/pulse_burst_detect_u32_test.c"
"${ROOT}/tests/pulse_train_count_u32_test.c"
"${ROOT}/tests/rc_cutoff_q_test.c"
"${ROOT}/tests/scalar_beta_filter_q_test_beta_c.c"
"${ROOT}/tests/seq_window_contains_u16_test_basic.c"
"${ROOT}/tests/seq_window_contains_u8_test_exhaustive.c"
"${ROOT}/tests/signal_abs_mean_differential.c"
"${ROOT}/tests/signal_offset_ac_rms_differential.c"
"${ROOT}/tests/signal_shape_factors_differential.c"
"${ROOT}/tests/spectral_centroid_q_test_spectral_centroid_q.c"
"${ROOT}/tests/spectral_flatness_q_test_driver.c"
"${ROOT}/tests/spectral_flatness_q_test_spectral_flatness_q.c"
"${ROOT}/tests/spectral_rolloff_q_test_driver.c"
"${ROOT}/tests/spectral_rolloff_q_test_spectral_rolloff_q.c"
"${ROOT}/tests/thd_estimate_q_test_driver.c"
"${ROOT}/tests/thd_estimate_q_test_thd_estimate_q.c"
"${ROOT}/tests/twiddle_q_test_twiddle_q.c"
"${ROOT}/tests/valley_prominence_i32_sanitizer_smoke.c"
"${ROOT}/tests/valley_sequence_count_u32_sanitizer_smoke.c"
"${ROOT}/tests/valley_width_u32_sanitizer_smoke.c"
"${ROOT}/tests/vibration_crest_q_test_basic.c"
"${ROOT}/tests/wave_amplitude_scale_q_test_amplitude_scale.c"
"${ROOT}/tests/window_bartlett_q_differential.c"
"${ROOT}/tests/window_bartlett_q_invalid.c"
"${ROOT}/tests/window_gain_coherent_q_differential.c"
"${ROOT}/tests/window_gain_coherent_q_invalid.c"
"${ROOT}/tests/window_sum_q_differential.c"
"${ROOT}/tests/window_sum_q_invalid.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/ac_dc_offset_q.c"
"${ROOT}/src/ac_form_factor_q.c"
"${ROOT}/src/ac_peak_q.c"
"${ROOT}/src/amplitude_modulation_depth_q.c"
"${ROOT}/src/boxcar_filter_i32.c"
"${ROOT}/src/dds_freq_to_step_u32.c"
"${ROOT}/src/dds_step_to_freq_q.c"
"${ROOT}/src/debounce_edge_lockout.c"
"${ROOT}/src/decay_step_i32.c"
"${ROOT}/src/dft_bin_q.c"
"${ROOT}/src/dither_round_i32.c"
"${ROOT}/src/doppler_frequency_q.c"
"${ROOT}/src/doppler_velocity_q.c"
"${ROOT}/src/encoder_quadrature_delta_i32.c"
"${ROOT}/src/envelope_attack_release_q.c"
"${ROOT}/src/fft_bitrev_pairs_u32.c"
"${ROOT}/src/fft_butterfly_q.c"
"${ROOT}/src/fft_hz_bin_q.c"
"${ROOT}/src/fft_is_valid_size_u32.c"
"${ROOT}/src/fft_log2_size_u32.c"
"${ROOT}/src/fft_real_bins_u32.c"
"${ROOT}/src/fft_total_butterflies_u32.c"
"${ROOT}/src/fir_nonzero_span_u32.c"
"${ROOT}/src/fir_normalize_dc_q.c"
"${ROOT}/src/fir_sparse_count_u32.c"
"${ROOT}/src/first_difference_i32.c"
"${ROOT}/src/frequency_bin_error_q.c"
"${ROOT}/src/goertzel_mag_q.c"
"${ROOT}/src/goertzel_phase_q.c"
"${ROOT}/src/goertzel_power_q.c"
"${ROOT}/src/hz_from_frequency_bin_q.c"
"${ROOT}/src/chirp_linear_step_q.c"
"${ROOT}/src/chirp_log_step_q.c"
"${ROOT}/src/iir_biquad_nyquist_q.c"
"${ROOT}/src/iir_dc_gain_q.c"
"${ROOT}/src/iir_nyquist_gain_q.c"
"${ROOT}/src/lc_resonance_q.c"
"${ROOT}/src/led_fade_step_u8.c"
"${ROOT}/src/nco_frequency_word_u32.c"
"${ROOT}/src/noise_peak_to_peak_i32.c"
"${ROOT}/src/pcm_clip_detect_i32.c"
"${ROOT}/src/pcm_envelope_q.c"
"${ROOT}/src/peak_prominence_i32.c"
"${ROOT}/src/peak_sequence_count_u32.c"
"${ROOT}/src/peak_to_peak_running_i32.c"
"${ROOT}/src/peak_width_u32.c"
"${ROOT}/src/poly_sign_change_i32.c"
"${ROOT}/src/pulse_burst_detect_u32.c"
"${ROOT}/src/pulse_max_width_u32.c"
"${ROOT}/src/pulse_min_width_u32.c"
"${ROOT}/src/pulse_train_count_u32.c"
"${ROOT}/src/radar_peak_interp_q.c"
"${ROOT}/src/rc_cutoff_q.c"
"${ROOT}/src/scalar_beta_filter_q.c"
"${ROOT}/src/seq_window_contains_u16.c"
"${ROOT}/src/seq_window_contains_u8.c"
"${ROOT}/src/signal_abs_mean_i32.c"
"${ROOT}/src/signal_ac_rms_i32.c"
"${ROOT}/src/signal_clearance_factor_q.c"
"${ROOT}/src/signal_clip_count_u32.c"
"${ROOT}/src/signal_dc_offset_i32.c"
"${ROOT}/src/signal_form_factor_q.c"
"${ROOT}/src/signal_impulse_factor_q.c"
"${ROOT}/src/signal_saturation_ratio_q.c"
"${ROOT}/src/spectral_centroid_q.c"
"${ROOT}/src/spectral_flatness_q.c"
"${ROOT}/src/spectral_rolloff_q.c"
"${ROOT}/src/spectrum_peak_bin_u32.c"
"${ROOT}/src/thd_estimate_q.c"
"${ROOT}/src/twiddle_q.c"
"${ROOT}/src/valley_prominence_i32.c"
"${ROOT}/src/valley_sequence_count_u32.c"
"${ROOT}/src/valley_width_u32.c"
"${ROOT}/src/vibration_crest_q.c"
"${ROOT}/src/wave_amplitude_scale_q.c"
"${ROOT}/src/window_bartlett_q.c"
"${ROOT}/src/window_gain_coherent_q.c"
"${ROOT}/src/window_sum_q.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/boxcar_filter_i32_test_boxcar.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/chirp_linear_step_q_test_chirp_linear.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/chirp_log_step_q_test_chirp_log.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/clip_saturation_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/debounce_edge_lockout_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/decay_step_i32_test_decay_step.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/dft_bin_q_test_dft_bin_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/direct_coverage_gaps.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/dither_round_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/encoder_quadrature_delta_i32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/envelope_attack_release_q_test_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/envelope_attack_release_q_test_envelope_attack_release_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/fft_butterfly_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/fft_butterfly_q_test_fft_butterfly_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/first_difference_i32_contract.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/fir_nonzero_span_u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/fir_nonzero_span_u32_test_check.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/fir_normalize_dc_q_test_normalize.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/fir_sparse_count_u32_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/fir_sparse_count_u32_test_check.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/frequency_bin_error_q_test_bin_error_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_21)
set_source_files_properties("${ROOT}/tests/goertzel_mag_q_test_goertzel_mag_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
set_source_files_properties("${ROOT}/tests/goertzel_phase_q_test_goertzel_phase_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_23)
set_source_files_properties("${ROOT}/tests/goertzel_power_q_test_goertzel_power_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_24)
set_source_files_properties("${ROOT}/tests/hz_from_frequency_bin_q_test_hz_from_frequency_bin_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_25)
set_source_files_properties("${ROOT}/tests/iir_biquad_nyquist_q_test_check.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_26)
set_source_files_properties("${ROOT}/tests/iir_dc_gain_q_test_check.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_27)
set_source_files_properties("${ROOT}/tests/iir_nyquist_gain_q_test_check.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_28)
set_source_files_properties("${ROOT}/tests/lc_resonance_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_29)
set_source_files_properties("${ROOT}/tests/led_fade_step_u8_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_30)
set_source_files_properties("${ROOT}/tests/led_fade_step_u8_test_long_run.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_31)
set_source_files_properties("${ROOT}/tests/nco_frequency_word_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_32)
set_source_files_properties("${ROOT}/tests/noise_peak_to_peak_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_33)
set_source_files_properties("${ROOT}/tests/pcm_clip_detect_i32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_34)
set_source_files_properties("${ROOT}/tests/pcm_envelope_q_differential_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_35)
set_source_files_properties("${ROOT}/tests/pcm_envelope_q_longrun_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_36)
set_source_files_properties("${ROOT}/tests/peak_prominence_i32_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_37)
set_source_files_properties("${ROOT}/tests/peak_sequence_count_u32_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_38)
set_source_files_properties("${ROOT}/tests/peak_to_peak_running_i32_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_39)
set_source_files_properties("${ROOT}/tests/peak_width_u32_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_40)
set_source_files_properties("${ROOT}/tests/poly_sign_change_i32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_41)
set_source_files_properties("${ROOT}/tests/pulse_burst_detect_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_42)
set_source_files_properties("${ROOT}/tests/pulse_train_count_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_43)
set_source_files_properties("${ROOT}/tests/rc_cutoff_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_44)
set_source_files_properties("${ROOT}/tests/scalar_beta_filter_q_test_beta_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_45)
set_source_files_properties("${ROOT}/tests/seq_window_contains_u16_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_46)
set_source_files_properties("${ROOT}/tests/seq_window_contains_u8_test_exhaustive.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_47)
set_source_files_properties("${ROOT}/tests/signal_abs_mean_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_48)
set_source_files_properties("${ROOT}/tests/signal_offset_ac_rms_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_49)
set_source_files_properties("${ROOT}/tests/signal_shape_factors_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_50)
set_source_files_properties("${ROOT}/tests/spectral_centroid_q_test_spectral_centroid_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_51)
set_source_files_properties("${ROOT}/tests/spectral_flatness_q_test_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_52)
set_source_files_properties("${ROOT}/tests/spectral_flatness_q_test_spectral_flatness_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_53)
set_source_files_properties("${ROOT}/tests/spectral_rolloff_q_test_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_54)
set_source_files_properties("${ROOT}/tests/spectral_rolloff_q_test_spectral_rolloff_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_55)
set_source_files_properties("${ROOT}/tests/thd_estimate_q_test_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_56)
set_source_files_properties("${ROOT}/tests/thd_estimate_q_test_thd_estimate_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_57)
set_source_files_properties("${ROOT}/tests/twiddle_q_test_twiddle_q.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_58)
set_source_files_properties("${ROOT}/tests/valley_prominence_i32_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_59)
set_source_files_properties("${ROOT}/tests/valley_sequence_count_u32_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_60)
set_source_files_properties("${ROOT}/tests/valley_width_u32_sanitizer_smoke.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_61)
set_source_files_properties("${ROOT}/tests/vibration_crest_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_62)
set_source_files_properties("${ROOT}/tests/wave_amplitude_scale_q_test_amplitude_scale.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_63)
set_source_files_properties("${ROOT}/tests/window_bartlett_q_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_64)
set_source_files_properties("${ROOT}/tests/window_bartlett_q_invalid.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_65)
set_source_files_properties("${ROOT}/tests/window_gain_coherent_q_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_66)
set_source_files_properties("${ROOT}/tests/window_gain_coherent_q_invalid.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_67)
set_source_files_properties("${ROOT}/tests/window_sum_q_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_68)
set_source_files_properties("${ROOT}/tests/window_sum_q_invalid.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_69)
