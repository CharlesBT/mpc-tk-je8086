# Changelog

## 1.1.0

### Engine and SDK

- Update the JP-8000 emulation to Gearmulator 2.2.28 and build the ARM64 plugin with MPC Plugin SDK 1.1. [Migration and validation](docs/gearmulator-2.2.28.md)

### Fixes

- Hide the Q-Link highlight while naming a favourite and restore the active group when the keyboard closes. [MPC validation](docs/gearmulator-2.2.28.md#favourite-keyboard-and-q-links)

### Optimizations

- Reduce H8 bus mapping storage, resolve GRAM routes at compile time and transfer ROM ownership to the device after reading factory presets. [Engine validation](docs/gearmulator-2.2.28.md#cpu-and-memory-optimization-on-december-2-2026)
- Reuse radio-button faces while preserving the original option labels and states. [Skin validation](docs/tests/2026-12-02-radio-buttons.md)
- Skip audio input resampling for the JP-8000, share preset catalogues across compatible instances, and reduce idle interface polling. [CPU and RAM validation](docs/gearmulator-2.2.28.md#jp-8000-input-resampling-catalogue-sharing-and-interface-polling)
- Add opt-in `cropped` and `cropped-65` skin profiles that reuse the stationary knob pixels at every pose.
- Extend `JE_PROFILE` with per-ASIC CPU samples and counts of native frames, interpreted frames, and compile requests.
