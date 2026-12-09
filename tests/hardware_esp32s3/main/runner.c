#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_21(void);
static int invoke_21(void) { return hw_test_21(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
int hw_test_23(void);
static int invoke_23(void) { return hw_test_23(); }
int hw_test_24(void);
static int invoke_24(void) { return hw_test_24(); }
int hw_test_25(void);
static int invoke_25(void) { return hw_test_25(); }
int hw_test_26(void);
static int invoke_26(void) { return hw_test_26(); }
int hw_test_27(void);
static int invoke_27(void) { return hw_test_27(); }
int hw_test_28(void);
static int invoke_28(void) { return hw_test_28(); }
int hw_test_29(void);
static int invoke_29(void) { return hw_test_29(); }
int hw_test_30(void);
static int invoke_30(void) { return hw_test_30(); }
int hw_test_31(void);
static int invoke_31(void) { return hw_test_31(); }
int hw_test_32(void);
static int invoke_32(void) { return hw_test_32(); }
int hw_test_33(void);
static int invoke_33(void) { return hw_test_33(); }
int hw_test_34(void);
static int invoke_34(void) { return hw_test_34(); }
int hw_test_35(void);
static int invoke_35(void) { return hw_test_35(); }
int hw_test_36(void);
static int invoke_36(void) { return hw_test_36(); }
int hw_test_37(void);
static int invoke_37(void) { return hw_test_37(); }
int hw_test_38(void);
static int invoke_38(void) { return hw_test_38(); }
int hw_test_39(void);
static int invoke_39(void) { return hw_test_39(); }
int hw_test_40(void);
static int invoke_40(void) { return hw_test_40(); }
int hw_test_41(void);
static int invoke_41(void) { return hw_test_41(); }
int hw_test_42(void);
static int invoke_42(void) { return hw_test_42(); }
int hw_test_43(void);
static int invoke_43(void) { return hw_test_43(); }
int hw_test_44(void);
static int invoke_44(void) { return hw_test_44(); }
int hw_test_45(void);
static int invoke_45(void) { return hw_test_45(); }
int hw_test_46(void);
static int invoke_46(void) { return hw_test_46(); }
int hw_test_47(void);
static int invoke_47(void) { return hw_test_47(); }
int hw_test_48(void);
static int invoke_48(void) { return hw_test_48(); }
int hw_test_49(void);
static int invoke_49(void) { return hw_test_49(); }
int hw_test_50(void);
static int invoke_50(void) { return hw_test_50(); }
int hw_test_51(void);
static int invoke_51(void) { return hw_test_51(); }
int hw_test_52(void);
static int invoke_52(void) { return hw_test_52(); }
int hw_test_53(void);
static int invoke_53(void) { return hw_test_53(); }
int hw_test_54(void);
static int invoke_54(void) { return hw_test_54(); }
int hw_test_55(void);
static int invoke_55(void) { return hw_test_55(); }
int hw_test_56(void);
static int invoke_56(void) { return hw_test_56(); }
int hw_test_57(void);
static int invoke_57(void) { return hw_test_57(); }
int hw_test_58(void);
static int invoke_58(void) { return hw_test_58(); }
int hw_test_59(void);
static int invoke_59(void) { return hw_test_59(); }
int hw_test_60(void);
static int invoke_60(void) { return hw_test_60(); }
int hw_test_61(void);
static int invoke_61(void) { return hw_test_61(); }
int hw_test_62(void);
static int invoke_62(void) { return hw_test_62(); }
int hw_test_63(void);
static int invoke_63(void) { return hw_test_63(); }
int hw_test_64(int argc, char **argv);
static int invoke_64(void) { return hw_test_64(0, NULL); }
int hw_test_65(void);
static int invoke_65(void) { return hw_test_65(); }
int hw_test_66(void);
static int invoke_66(void) { return hw_test_66(); }
int hw_test_67(void);
static int invoke_67(void) { return hw_test_67(); }
int hw_test_68(void);
static int invoke_68(void) { return hw_test_68(); }
int hw_test_69(void);
static int invoke_69(void) { return hw_test_69(); }
static const hw_test_case tests[] = {
  { "boxcar_filter_i32_test_boxcar", invoke_0 },
  { "chirp_linear_step_q_test_chirp_linear", invoke_1 },
  { "chirp_log_step_q_test_chirp_log", invoke_2 },
  { "clip_saturation_differential", invoke_3 },
  { "debounce_edge_lockout_test", invoke_4 },
  { "decay_step_i32_test_decay_step", invoke_5 },
  { "dft_bin_q_test_dft_bin_q", invoke_6 },
  { "direct_coverage_gaps", invoke_7 },
  { "dither_round_i32_test_basic", invoke_8 },
  { "encoder_quadrature_delta_i32_test", invoke_9 },
  { "envelope_attack_release_q_test_driver", invoke_10 },
  { "envelope_attack_release_q_test_envelope_attack_release_q", invoke_11 },
  { "fft_butterfly_differential", invoke_12 },
  { "fft_butterfly_q_test_fft_butterfly_q", invoke_13 },
  { "first_difference_i32_contract", invoke_14 },
  { "fir_nonzero_span_u32_differential", invoke_15 },
  { "fir_nonzero_span_u32_test_check", invoke_16 },
  { "fir_normalize_dc_q_test_normalize", invoke_18 },
  { "fir_sparse_count_u32_differential", invoke_19 },
  { "fir_sparse_count_u32_test_check", invoke_20 },
  { "frequency_bin_error_q_test_bin_error_q", invoke_21 },
  { "goertzel_mag_q_test_goertzel_mag_q", invoke_22 },
  { "goertzel_phase_q_test_goertzel_phase_q", invoke_23 },
  { "goertzel_power_q_test_goertzel_power_q", invoke_24 },
  { "hz_from_frequency_bin_q_test_hz_from_frequency_bin_q", invoke_25 },
  { "iir_biquad_nyquist_q_test_check", invoke_26 },
  { "iir_dc_gain_q_test_check", invoke_27 },
  { "iir_nyquist_gain_q_test_check", invoke_28 },
  { "lc_resonance_q_test", invoke_29 },
  { "led_fade_step_u8_test_exhaustive", invoke_30 },
  { "led_fade_step_u8_test_long_run", invoke_31 },
  { "nco_frequency_word_differential", invoke_32 },
  { "noise_peak_to_peak_i32_test_basic", invoke_33 },
  { "pcm_clip_detect_i32_test", invoke_34 },
  { "pcm_envelope_q_differential_test", invoke_35 },
  { "pcm_envelope_q_longrun_test", invoke_36 },
  { "peak_prominence_i32_sanitizer_smoke", invoke_37 },
  { "peak_sequence_count_u32_sanitizer_smoke", invoke_38 },
  { "peak_to_peak_running_i32_sanitizer_smoke", invoke_39 },
  { "peak_width_u32_sanitizer_smoke", invoke_40 },
  { "poly_sign_change_i32_test", invoke_41 },
  { "pulse_burst_detect_u32_test", invoke_42 },
  { "pulse_train_count_u32_test", invoke_43 },
  { "rc_cutoff_q_test", invoke_44 },
  { "scalar_beta_filter_q_test_beta_c", invoke_45 },
  { "seq_window_contains_u16_test_basic", invoke_46 },
  { "seq_window_contains_u8_test_exhaustive", invoke_47 },
  { "signal_abs_mean_differential", invoke_48 },
  { "signal_offset_ac_rms_differential", invoke_49 },
  { "signal_shape_factors_differential", invoke_50 },
  { "spectral_centroid_q_test_spectral_centroid_q", invoke_51 },
  { "spectral_flatness_q_test_driver", invoke_52 },
  { "spectral_flatness_q_test_spectral_flatness_q", invoke_53 },
  { "spectral_rolloff_q_test_driver", invoke_54 },
  { "spectral_rolloff_q_test_spectral_rolloff_q", invoke_55 },
  { "thd_estimate_q_test_driver", invoke_56 },
  { "thd_estimate_q_test_thd_estimate_q", invoke_57 },
  { "twiddle_q_test_twiddle_q", invoke_58 },
  { "valley_prominence_i32_sanitizer_smoke", invoke_59 },
  { "valley_sequence_count_u32_sanitizer_smoke", invoke_60 },
  { "valley_width_u32_sanitizer_smoke", invoke_61 },
  { "vibration_crest_q_test_basic", invoke_62 },
  { "wave_amplitude_scale_q_test_amplitude_scale", invoke_63 },
  { "window_bartlett_q_differential", invoke_64 },
  { "window_bartlett_q_invalid", invoke_65 },
  { "window_gain_coherent_q_differential", invoke_66 },
  { "window_gain_coherent_q_invalid", invoke_67 },
  { "window_sum_q_differential", invoke_68 },
  { "window_sum_q_invalid", invoke_69 },
};
void app_main(void) {
  unsigned passed=0u, first_failed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for (unsigned i=0u; i<total; ++i) {
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name); }
    else { if(first_failed==0u) first_failed=i+1u; printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc); }
  }
  if (passed==total) printf("SIGNOVA_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("SIGNOVA_HW_FAIL|passed=%u/%u|first_failed=%u\n",passed,total,first_failed);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
