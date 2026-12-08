cmake_minimum_required(VERSION 3.20)
project(Signova VERSION 0.1.0 LANGUAGES C)

option(SIGNOVA_BUILD_TESTS "Build Signova tests" OFF)
option(SIGNOVA_BUILD_EXAMPLES "Build Signova examples" OFF)
option(SIGNOVA_STRICT_WARNINGS "Enable strict warnings for Signova targets" ON)
option(SIGNOVA_BUILD_INT128_REFERENCE_TESTS "Build optional __int128 oracle tests when supported" ON)

include(CheckCSourceCompiles)
check_c_source_compiles("int main(void) { __int128 value = 7; return (int)(value / 3 + value % 3) - 3; }" SIGNOVA_COMPILER_HAS_INT128)

add_library(signova STATIC
    src/ac_dc_offset_q.c
    src/ac_form_factor_q.c
    src/ac_peak_q.c
    src/amplitude_modulation_depth_q.c
    src/boxcar_filter_i32.c
    src/chirp_linear_step_q.c
    src/chirp_log_step_q.c
    src/dds_freq_to_step_u32.c
    src/dds_step_to_freq_q.c
    src/debounce_edge_lockout.c
    src/decay_step_i32.c
    src/dft_bin_q.c
    src/dither_round_i32.c
    src/doppler_frequency_q.c
    src/doppler_velocity_q.c
    src/encoder_quadrature_delta_i32.c
    src/envelope_attack_release_q.c
    src/fft_bitrev_pairs_u32.c
    src/fft_butterfly_q.c
    src/fft_hz_bin_q.c
    src/fft_is_valid_size_u32.c
    src/fft_log2_size_u32.c
    src/fft_real_bins_u32.c
    src/fft_total_butterflies_u32.c
    src/fir_nonzero_span_u32.c
    src/fir_normalize_dc_q.c
    src/fir_sparse_count_u32.c
    src/first_difference_i32.c
    src/frequency_bin_error_q.c
    src/goertzel_mag_q.c
    src/goertzel_phase_q.c
    src/goertzel_power_q.c
    src/hz_from_frequency_bin_q.c
    src/iir_biquad_nyquist_q.c
    src/iir_dc_gain_q.c
    src/iir_nyquist_gain_q.c
    src/lc_resonance_q.c
    src/led_fade_step_u8.c
    src/nco_frequency_word_u32.c
    src/noise_peak_to_peak_i32.c
    src/pcm_clip_detect_i32.c
    src/pcm_envelope_q.c
    src/peak_prominence_i32.c
    src/peak_sequence_count_u32.c
    src/peak_to_peak_running_i32.c
    src/peak_width_u32.c
    src/poly_sign_change_i32.c
    src/pulse_burst_detect_u32.c
    src/pulse_max_width_u32.c
    src/pulse_min_width_u32.c
    src/pulse_train_count_u32.c
    src/radar_peak_interp_q.c
    src/rc_cutoff_q.c
    src/scalar_beta_filter_q.c
    src/seq_window_contains_u16.c
    src/seq_window_contains_u8.c
    src/signal_abs_mean_i32.c
    src/signal_ac_rms_i32.c
    src/signal_clearance_factor_q.c
    src/signal_clip_count_u32.c
    src/signal_dc_offset_i32.c
    src/signal_form_factor_q.c
    src/signal_impulse_factor_q.c
    src/signal_saturation_ratio_q.c
    src/spectral_centroid_q.c
    src/spectral_flatness_q.c
    src/spectral_rolloff_q.c
    src/spectrum_peak_bin_u32.c
    src/thd_estimate_q.c
    src/twiddle_q.c
    src/valley_prominence_i32.c
    src/valley_sequence_count_u32.c
    src/valley_width_u32.c
    src/vibration_crest_q.c
    src/wave_amplitude_scale_q.c
    src/window_bartlett_q.c
    src/window_gain_coherent_q.c
    src/window_sum_q.c
)
add_library(Signova::Signova ALIAS signova)
set_target_properties(signova PROPERTIES EXPORT_NAME Signova)
target_compile_features(signova PUBLIC c_std_99)
set_target_properties(signova PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
target_include_directories(signova PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
if(SIGNOVA_STRICT_WARNINGS)
    if(MSVC)
        target_compile_options(signova PRIVATE /W4 /WX)
    else()
        target_compile_options(signova PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
install(TARGETS signova EXPORT SignovaTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/signova DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT SignovaTargets FILE SignovaTargets.cmake NAMESPACE Signova:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Signova)
configure_package_config_file(cmake/SignovaConfig.cmake.in ${CMAKE_CURRENT_BINARY_DIR}/SignovaConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Signova)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/SignovaConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/SignovaConfig.cmake ${CMAKE_CURRENT_BINARY_DIR}/SignovaConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Signova)

if(SIGNOVA_BUILD_TESTS)
    enable_testing()
    file(GLOB SIGNOVA_LEGACY_TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c)
    list(FILTER SIGNOVA_LEGACY_TEST_SOURCES EXCLUDE REGEX "/direct_coverage_gaps\\.c$")
    foreach(test_source IN LISTS SIGNOVA_LEGACY_TEST_SOURCES)
        file(READ ${test_source} test_contents)
        if(test_contents MATCHES "__int128|__uint128_t" AND
           (NOT SIGNOVA_BUILD_INT128_REFERENCE_TESTS OR NOT SIGNOVA_COMPILER_HAS_INT128))
            message(STATUS "Skipping optional __int128 oracle test (disabled or unsupported): ${test_source}")
            continue()
        endif()
        get_filename_component(test_name ${test_source} NAME_WE)
        string(SHA1 test_hash "${test_name}")
        string(SUBSTRING "${test_hash}" 0 8 test_short_hash)
        set(test_target signova_t_${test_short_hash})
        add_executable(${test_target} ${test_source})
        target_link_libraries(${test_target} PRIVATE Signova::Signova)
        if(MSVC)
            target_compile_options(${test_target} PRIVATE /W4 /WX "/FI${CMAKE_CURRENT_SOURCE_DIR}/tests/enable_assert.h")
            target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
        else()
            target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG -include ${CMAKE_CURRENT_SOURCE_DIR}/tests/enable_assert.h)
        endif()
        add_test(NAME Signova.Legacy.${test_name} COMMAND ${test_target})
    endforeach()

    add_executable(signova_test_direct_coverage tests/direct_coverage_gaps.c)
    target_link_libraries(signova_test_direct_coverage PRIVATE Signova::Signova)
    if(MSVC)
        target_compile_options(signova_test_direct_coverage PRIVATE /W4 /WX "/FI${CMAKE_CURRENT_SOURCE_DIR}/tests/enable_assert.h")
    else()
        target_compile_options(signova_test_direct_coverage PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG -include ${CMAKE_CURRENT_SOURCE_DIR}/tests/enable_assert.h)
    endif()
    add_test(NAME Signova.DirectCoverageGaps COMMAND signova_test_direct_coverage)

    file(GLOB SIGNOVA_PUBLIC_HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/signova/*.h)
    foreach(header IN LISTS SIGNOVA_PUBLIC_HEADERS)
        get_filename_component(header_name ${header} NAME)
        string(REPLACE ".h" "" check_name ${header_name})
        set(check_source ${CMAKE_CURRENT_BINARY_DIR}/${check_name}_header_check.c)
        file(WRITE ${check_source} "#include <signova/${header_name}>\nint main(void) { return 0; }\n")
        add_executable(signova_header_${check_name} ${check_source})
        target_link_libraries(signova_header_${check_name} PRIVATE Signova::Signova)
        add_test(NAME Signova.Header.${check_name} COMMAND signova_header_${check_name})
    endforeach()
    set(cxx_check ${CMAKE_CURRENT_BINARY_DIR}/signova_cpp_header_check.cpp)
    file(WRITE ${cxx_check} "#include <signova/signova.h>\nint main() { return 0; }\n")
    enable_language(CXX)
    add_executable(signova_cpp_header_check ${cxx_check})
    target_link_libraries(signova_cpp_header_check PRIVATE Signova::Signova)
    add_test(NAME Signova.Header.CXX COMMAND signova_cpp_header_check)
endif()

if(SIGNOVA_BUILD_EXAMPLES)
    add_executable(signova_spectrum_peak examples/spectrum_peak.c)
    target_link_libraries(signova_spectrum_peak PRIVATE Signova::Signova)
endif()
