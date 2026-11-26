# Functional guide

Signova groups low-level signal work into practical API families:

- **Waveform measurement:** DC/AC level, RMS, form/impulse/clearance factors, clipping and saturation.
- **Peak and pulse analysis:** pulse widths, peak/valley prominence, width, sequences, and running peak-to-peak state.
- **Filters and signal dynamics:** boxcar, FIR/IIR helpers, scalar beta, envelope, and decay operations.
- **Frequency and oscillators:** RC/LC characteristics, Doppler conversion, DDS/NCO phase steps, and frequency-bin mappings.
- **Spectral analysis:** DFT, Goertzel, FFT sizing/butterfly helpers, spectrum peak, centroid, flatness, rolloff, and THD estimates.
- **Windows and transforms:** Bartlett and coherent-gain calculations, phase twiddles, and amplitude scaling.

Use the per-operation headers and [API reference](API_REFERENCE.md) for units, valid ranges, return values, and failure behavior. Several operations preserve experimental naming in their public identifiers; consult their contracts before treating them as generally validated.
