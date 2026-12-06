# JE8086 single-skin checks

## Windows ARM64 build and SDK package

- Version 1.1.0, VST UID JE86. The Release link rebuilt the plugin entry point against the existing engine libraries for AArch64 GNU/Linux.
- Package TK-JE8086-1.1.0-mpc-sdk-arm64.zip, SHA-256 65470511dc2b02ffbd054fd9c0906bd5cd19c86a916d917fd8ed1c4a9859ff11.
- Module VST/je8086-arm64.so, SHA-256 ef10c1225bcf2c8a04d26bcfc603857f47f91480772ed5b28c0f39a345893869.
- ARM64 package validation passed with 0 errors, 0 warnings. ZIP integrity, binary identity, ELF architecture and exported VST entry point passed.

## UI-01

Pass. jeTrancy. 13 tabs and 298 PNG files. The full filmstrips, tab structure and Q-Link maps match the shipped profile. Every referenced PNG was present.

## MPC One Gen 2

Ticket 157. Replacement passed installed binary SHA-256, active skin inventory and preservation of 49 user files. 300 skin files matched the SDK archive. Firmware 3.10.1.12. Previous installation backed up at /storage/.je8086-tk.XXbnzY4Y/previous.

- AUD-01 Pass. ARM64 harness produced non-silent audio, maximum peak -8.81 dBFS.
- REL-01 Blocked. Installed and checked SHA-256 on disk. MPC service restarted. Evidence: D:\SOURCES\2_PROJECTS\mpc\.tmp\runs\tk-arm64\2026-12-06-single-skin-01\logs\je8086-install.log Application loading and project playback require confirmation.
- UI-02 Blocked. The plug-in editor was not exercised in the MPC application.
- PAR-02 Blocked. Physical Q-Links were unavailable to this installation session.
- STA-04 Blocked. Project recall and automation in the MPC application require confirmation.
