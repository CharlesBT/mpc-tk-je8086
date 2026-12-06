# 0-TK-JE8086 plugin name

Checked on Windows on 2026-12-06. Source snapshot based on `1d30ae903b47aec7a2097dc363555a4a0f166954` with the original checkout's local edits. [Changelog](../../CHANGELOG.md)

| Case | Target | Status | Observation |
| --- | --- | --- | --- |
| Name metadata | Source | Pass | The manifest and SDK frontend declare `0-TK-JE8086`. The OpenMPC generator's VST entry reports this name and the original UID. The package script uses the same label for the staged folder and catalog entry. |
| BLD-02 | ARM64 | Blocked | Zig could not generate the AArch64 toolchain support objects in this Windows session. |
| BLD-03 | SDK package | Not run | Requires a linked ARM64 module from this checkout. |
| REL-01 | MPC application | Not run | Requires installation of the renamed package and verification in the browser. |

The VST UID and resource paths match the original checkout. Side-by-side installation with the original instrument has no validation for this change.
