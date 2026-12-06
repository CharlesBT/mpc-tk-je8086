# Gearmulator 2.2.30 migration · 2026-12-06

The candidate is based on `da7c119` with the local source changes in this checkout. Gearmulator is pinned to `451e71abb1bd4c7edb35d7fc7d514456270c7218`. See [source provenance](../../src/VENDORED.md) for the scope of the import.

The demand-paged H8/3002 memory and shared ESP kernels remain in the sources. The Gearmulator board worker and rings are still allocated on demand. The ESP allocator retains the existing module lifetime so normal unload reclaims it.

## Local verification

- **Source integration.** The upstream comparison matched the existing DSP56300, mc68k and AsmJit revisions. The Git whitespace check passed.
- **BLD-02 · ARM64 module.** **Pass.** The Linux AArch64 candidate exports only `VSTPluginMain`, requires glibc up to 2.34, and has no RPATH or RUNPATH. Module SHA-256 `3be1f8da55be3d934449734b547435cd0ddf15c941b5371c3e504b5eaddf82c9`.
- **SDK folder.** The repository validator passed with the candidate module and the declared resources.
- **Native checks.** The Windows x64 board-thread simulation passed its fixed, randomized, split-render, and input scenarios. The ESP ERAM fixture passed. The H8/3002 memory fixture passed on Windows.

## MPC One Gen 2

**Not run.** The hardware session was deferred. On-device CPU, PSS and playable latency, saved-project recall, and Arrange Bounce to Audio Track (AUD-05) remain to be measured with the exact ARM64 module. For AUD-05, the bounced track must be verified after reopening with the source muted.
