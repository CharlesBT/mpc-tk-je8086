# TK data layout and upgrade

The direct SDK build and the catalog route stage je8086/ at the package root. The host migrates VST/je8086/ before creating the engine.

| Case | Environment | Result |
| --- | --- | --- |
| REL-01, local filesystem | Windows x64, MinGW GCC 11.2.0, C++17 | Pass. The shared test ran against this repository's migration header. The fixture checks byte-for-byte copies, preservation of conflicting originals, retry after a blocked destination, two simultaneous loads in one host and persistence of a deleted favourite after relaunch. |
| BLD-02, BLD-03 | Zig 0.16.0, ARM64 Linux, glibc up to 2.36 | Pass. The ARM64 validator and clean archive extraction verified the ELF, the declared binary path and root ROM and bank folders. ZIP: TK-JE8086-1.1.0-mpc-sdk-arm64.zip. SHA-256: `c0d003e4157aa3eef84b91a715a75abb0718315355a2ac8a740bf6b50c175dbb`. |
| REL-01, OpenMPC installer | Windows, Git Bash, disposable paths and MPC.settings | Pass. Clean install and update both ran. Seven active, legacy and migration marker paths were preserved byte for byte. The derived SDK ZIP also passed layout checks. |
| REL-01, STA-04 | MPC One Gen 2 application | Blocked. A physical update and project reopen have not been verified for this candidate. |

Reproduce the filesystem check from the MPC workspace, substituting a new, empty fixture path.

```powershell
g++ -std=c++17 -Wall -Wextra -Werror -I mpc-tk-je8086/src test-tk-data-layout.cpp -o tk-data-layout-test.exe
./tk-data-layout-test.exe ./tk-data-layout-fixture
```
