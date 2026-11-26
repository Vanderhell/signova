<p align="center"><img src="assets/banner.svg" alt="Signova signal-processing library"></p>

# Signova

[![C99 CI](https://github.com/Vanderhell/signova/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Vanderhell/signova/actions/workflows/ci.yml)

Signova is a modular C99 library of deterministic signal-processing and signal-measurement primitives for embedded and systems software. Its APIs cover waveform measurements, filters, spectral analysis, oscillators, pulse analysis, and signal-window utilities.

The modules operate on caller-owned buffers and state. The library requires no operating system or heap allocation. Floating-point/libm requirements are avoided by the production algorithms except where individual APIs document otherwise; consult the implementation and API contract for each operation.

## Capabilities

- Waveform and pulse measurements, clipping, peak and valley features
- FIR/IIR, boxcar, scalar-beta, envelope and decay operations
- FFT/DDS/NCO helpers, Goertzel and DFT calculations, spectral metrics
- Window functions, resonance and frequency conversions
- Independent translation units for selective integration

## Quick start

```c
#include <stdint.h>
#include <signova/signova_spectrum_peak_bin_u32.h>

int main(void)
{
    const uint32_t bins[] = { 1u, 7u, 3u };
    uint32_t index = 0u;
    if (!signova_spectrum_peak_bin_u32(bins, 3u, &index)) return 1;
    return index == 1u ? 0 : 1;
}
```

## CMake

```sh
cmake -S . -B build -DSIGNOVA_BUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Consumers can link the `Signova::Signova` target through `add_subdirectory()` or install and load the `Signova` CMake package with `find_package(Signova CONFIG REQUIRED)`. Tests are optional and disabled by default when Signova is consumed as a dependency.

For direct source integration, include the operation header under `include/signova/` and compile the corresponding `src/*.c` file. Functions using private FIR support also require `src/internal/fir_gain_dc_q.c`; CMake includes this support unit automatically.

## Compatibility and validation

Signova exposes 79 callable C APIs in namespaced public headers. The public API uses `signova_` function/type names and `SIGNOVA_` guards. The implementation targets strict C99. Release test checks are explicitly kept active.

Validation of this source revision is in progress. Current GCC 16.1.0 Debug and Release host suites each pass 144/144 registered checks. ESP32-S3 hardware validation is **HW NOT VERIFIED**. Per-operation cycles and isolated flash, static RAM, and stack measurements are **NOT MEASURED**. See [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md), and [Performance](docs/PERFORMANCE.md).

## Documentation

- [API reference](docs/API_REFERENCE.md)
- [Functional guide](docs/FAMILY_GUIDE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Testing](docs/TESTING.md)
- [Performance](docs/PERFORMANCE.md)
- [Audit](docs/AUDIT.md)

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
