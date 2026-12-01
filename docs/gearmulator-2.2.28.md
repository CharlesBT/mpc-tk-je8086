# Gearmulator 2.2.28 on MPC One Gen 2

The candidate uses Gearmulator's updated JP-8000 board, H8/3002 core and native ESP JIT. The MPC adapter owns the live and offline audio queues, SDK identity, parameter slots and project state. The reference is the local MPC optimization snapshot at `abf0f58`. The tested candidate source is `fe09487`.

Both binaries were built with Zig Release for `aarch64-linux-gnu.2.36`, targeting Cortex-A55, and MPC Plugin SDK 1.1 at `c2a720c87dd68cec2d95fe0382099f9b279c3707`. Tests ran in an isolated VST host on an MPC One Gen 2 with 4 GB of RAM and kernel `6.18.44-imb-2026-08-10-rt6`. Both runs used copies of the same JP-8000 1.05 ROM and SRAM, the Chariots U preset, and 128-frame blocks. The sustained playback and memory runs used 44.1 kHz with the skin closed.

| Binary | SHA-256 |
| --- | --- |
| Reference | `15423bbceeea7fc8ea2b5446524043ea10fb6982df2e30f521f25be28b645bed` |
| Gearmulator 2.2.28 candidate | `c3781b8ba92afb92705bedf26d6d17a3227955292b9dfc05b32096630fe46ad2` |

| Measured condition | Reference | Candidate |
| --- | ---: | ---: |
| PSS with one live instance | 11.0 MiB | 16.8 MiB |
| PSS with four live instances | 39.4 MiB | 61.6 MiB |
| Average process CPU with four instances holding notes, percentage of one core | 191.0% | 155.9% |
| Latest onset with four instances, including the patch attack and audio queue | 1,932 frames | 1,811 frames |
| Audio dropouts across four instances in a 60-second run | 0 | 0 |

CPU and onset values come from two passes per binary. Each candidate pass restarted four instances after a pause and generated audio on all four without a dropout. The audio producer used zero CPU ticks during the paused windows. Separating the ESP compiler threads from the producer's CPU mask corrected the dropouts observed in earlier migration variants. The candidate still has a higher resident memory cost than the reference.

- The H8 and ESP memory tests passed on ARM64. The BoardThread tests passed on ARM64 with direct rendering and with nonzero lookahead. Native tests covered H8 CPU and peripheral behavior, the ESP JIT worker and native/interpreter parity.
- The candidate read a 7,700-byte state saved by the reference and restored the edited cutoff to the same value. ROM absence produced the expected error.
- The lifecycle run passed removal during playback, state restore and close during boot. After the last close the host returned to one thread, three descriptors, and zero plugin mappings. It retained 18.3 MiB of PSS at 60 seconds. A separate allocator run showed about 18.5 MiB free in glibc arenas after the four instances closed.
- The explicit offline render at 44.1 kHz and the accelerated callback sequence at 48 kHz produced uninterrupted audio in the harness, followed by live playback. Arrange bounce on a distinct track and playback after reopening the project with the instrument muted remain to be verified in the MPC application.
- SDK 1.1 strict package validation passed with zero errors and warnings. The two device-side SDK dumps had identical metadata for all 306 parameter slots.

Local test evidence is in `build/gearmulator-2.2.28/mpc-one-g2-full.log` for the reference and interim candidate, `mpc-one-g2-affinity.log` for the final candidate and `package-validation-strict.log` for the packaged binary.
