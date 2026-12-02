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

## CPU and memory optimization on December 2, 2026

The reference is the Gearmulator 2.2.28 module from `fe09487`, SHA-256 `c3781b8ba92afb92705bedf26d6d17a3227955292b9dfc05b32096630fe46ad2`. The candidate resolves JP-8000 and JP-8080 GRAM routes at compile time. The H8 bus allocates per-line index tables only for 4 KiB regions with mixed mappings. After extracting presets, the adapter transfers the ROM buffer to the device constructor, saving one 512 KiB copy per running JP-8000 instance.

The ARM64 Release candidate targets Cortex-A55 using Zig, glibc 2.36 and MPC Plugin SDK 1.1. Its module SHA-256 is `e9a7801c9e72ebc07727d964a55e13528bbe2c9a9b760d6c0689a473acb64420`. Only the module differs between the packages. Strict SDK validation returned zero errors and zero warnings with the reference parameter dump. The candidate parameter dump is pending.

| Local check | Reference | Candidate |
| --- | ---: | ---: |
| Private committed memory per H8 bus on Windows x64, median of three runs of 16 buses | 17,070.8 KiB | 16,617.2 KiB |
| Synthetic JP-8000 ASIC sequence on Windows x64, median of four runs | 1,020.2 ms | 993.4 ms |
| Synthetic JP-8080 ASIC sequence on Windows x64, median of four runs | 1,269.9 ms | 1,149.9 ms |

The ASIC runs use synthetic GRAM transfers and 3.53 million frames without a ROM. The reference and candidate hashes match for each board. JP-8000 run-to-run variation exceeds the median difference. H8 private memory fell by 453.6 KiB per bus. Plugin PSS and playback CPU improvement remain unmeasured on MPC One Gen 2.

Six targeted Windows x64 tests passed in 3.67 s, including peripheral overlays crossing page boundaries. The log `native-core-ctest.log` records `je8086_h8_memory`, `je8086_esp_memory`, `h8300h_cpu`, `h8300h_periph`, `h8300h_periph2320` and `jitCompileWorkerTest`. The full x64 ESP parity test exceeded 35 s on both builds after five subtests without failure. ARM64 execution and ROM-based audio validation remain pending. The worktree base was `194f20c`. Local logs and packages are under `build/gearmulator-optimization/`. The command `python build/gearmulator-optimization/run-mpc-ab.py full --prepare-only` verified preparation of nine test files.

### Pending MPC checks

Compare both Release modules in the isolated VST harness and then the MPC One Gen 2 application using a project copy, the same ROM 1.05 and SRAM, Chariots U, and 128-frame blocks at 44.1 kHz. Record module and skin SHA-256, model, firmware, storage and allowed cores. Use reference, candidate, candidate, reference order and repeat at 48 kHz where applicable.

| Case | Check and criterion |
| --- | --- |
| BLD-01 / BLD-02 / UI-01 | Run the ARM64 low-level tests, compare VST identity and all 306 parameter slots, including types, defaults and ranges. Validate the package with the candidate dump and check all 13 Q-Link pages. |
| PERF-01 | Test one, two and four instances with callbacks paused, silent callbacks, held chords and preset changes. Compare per-process and per-thread CPU, boot time, callback p99 and max against 2.90 ms, deadline misses, dropouts, resume and note onset. Investigate any repeatable regression. |
| PERF-02 / LIF-02 | Run at least two 60 s four-instance passes and a longer application session. Record load peak, settled PSS with one, two and four instances, and residual memory at removal and after 60 s. Record MemAvailable, anonymous PSS, locked pages, hugetlb and graphics cache with the skin open and closed. Check zero dropouts, comparable output and onset, and residual memory across cycles. |
| LIF-01 / CNT-01 | Remove an instance during boot, restore or playback and confirm the survivor keeps playing. Check threads, descriptors and mappings after final removal. Verify a missing-ROM error and recovery with a valid ROM. |
| AUD-01 / AUD-03 / AUD-04 | Check notes, chords, releases, panic and transport, block sizes and 44.1/48 kHz switching. Compare two explicit 44.1 kHz and accelerated 48 kHz harness renders, then cancel and verify clean live recovery, finite stereo output and correct events and releases. |
| AUD-05 | Bounce twice to a separate Arranger track and try resampling where supported. Include known note positions, audible automation and a tail. Mute the source and verify the clip's position, duration, stereo sound and post-reopen playback. |
| STA-01–STA-04 / CNT-02 / CNT-03 | Restore a reference state, older project and edited two-instance states before first render and after pause. Exercise invalid state, fast preset changes and project reopen. Check sounds, edits, assignments and automation. |
| UI-02 / PAR-01 / PAR-02 | Check menus, touch, parameters and automation. Verify the physical filter Q-Link changes only its highlighted parameter and the audio continues when closing the skin. |
| REL-01 / REL-02 | Check package load and upgrade in a test setup with a copy of an existing project. Confirm user content and project playback and record model, firmware and module SHA-256. |
