#ifndef SIGNOVA_DIRECT_COVERAGE_H
#define SIGNOVA_DIRECT_COVERAGE_H
#include <signova/signova.h>
#include <stdio.h>
#define CHECK(expr) do { if (!(expr)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); return 1; } } while (0)
int main(void)
{
    const int16_t ac_samples[2] = { 100, -100 };
    const int16_t signal16[4] = { -2, -1, 1, 2 };
    const int32_t signal32[4] = { -2, -1, 1, 2 };
    const uint32_t widths[4] = { 9u, 2u, 7u, 4u };
    const uint32_t bins[4] = { 1u, 8u, 8u, 2u };
    uint32_t u32 = 0u, q16 = 0u;
    int32_t i32 = 0;
    int64_t i64 = 0;
    uint8_t u8 = 0u;
    CHECK(signova_ac_dc_offset_q15_experiment(ac_samples, 2u, &i32));
    CHECK(signova_ac_form_factor_q_experiment(ac_samples, 2u, &q16));
    CHECK(signova_ac_peak_q15_experiment(ac_samples, 2u, &u32));
    CHECK(signova_amplitude_modulation_depth_q16_16(1u, 2u, &u32));
    CHECK(signova_dds_freq_to_step_u32(1u, 8u, &u32));
    CHECK(signova_dds_step_to_freq_q(1u, 8u, &u32));
    CHECK(signova_doppler_frequency_q(1, 100000u, &i32));
    CHECK(signova_doppler_velocity_q(1, 100000u, &i64));
    CHECK(signova_fft_bitrev_pairs_u32(8u, &u32));
    CHECK(signova_fft_hz_bin_q(1u, 8u, 8u, &u32));
    CHECK(signova_fft_is_valid_size_u32(8u));
    CHECK(signova_fft_log2_size_u32(8u, &u8));
    CHECK(signova_fft_real_bins_u32(8u, &u32));
    CHECK(signova_fft_total_butterflies_u32(8u, &u32));
    CHECK(signova_nco_frequency_word_u32(1u, 8u, &u32));
    CHECK(signova_pulse_max_width_u32(widths, 4u, &u32));
    CHECK(signova_pulse_min_width_u32(widths, 4u, &u32));
    CHECK(signova_radar_peak_interp_q(1u, 4u, 2u, &i32));
    CHECK(signova_signal_abs_mean_i32(signal32, 4u, &u32));
    CHECK(signova_signal_ac_rms_i32(signal16, 4u, &u32));
    CHECK(signova_signal_clearance_factor_q(signal16, 4u, &q16));
    CHECK(signova_signal_clip_count_u32(signal32, 4u, &u32));
    CHECK(signova_signal_dc_offset_i32(signal32, 4u, &i32));
    CHECK(signova_signal_form_factor_q(signal16, 4u, &q16));
    CHECK(signova_signal_impulse_factor_q(signal16, 4u, &q16));
    CHECK(signova_signal_saturation_ratio_q(signal32, 4u, &q16));
    CHECK(signova_spectrum_peak_bin_u32(bins, 4u, &u32));
    return 0;
}
#endif

