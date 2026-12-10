# WSX 2 — Virtualized Xbox Environment

WSX 2 targets Windows PCs capable of running a hardware-virtualized guest environment.

## Design

- Windows-hosted lifecycle manager and C API shared with the WSX project.
- WHP is the initial low-level virtualization backend.
- Utility VM configuration and guest/host integration protocol.
- Planned Xbox-compatible virtual chipset and devices.
- OXOS is the intended default guest kernel, subject to source, license, binary provenance, and boot-compatibility verification.

## Current implementation (0.4.0 foundation)

- Logical lifecycle manager, C API, and logger.
- WHP capability probe and partition/memory-map smoke test.
- Utility VM configuration validation (default 256 MiB, one vCPU).
- Versioned guest integration message definitions.
- CLI commands: `demo`, `whp-info`, `whp-smoke`, and `vm-plan <name>`.

The WHP smoke test creates and tears down a test partition and vCPU; it does not execute guest instructions. The VM plan command validates configuration only. There is no guest boot, persistent VM manager, transport, Xbox chipset, NV2A translation, or firmware implementation yet.

## Build

Requires CMake 3.20+, a C/C++20 compiler, and on 64-bit Windows a Windows SDK with WHP headers/libraries.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\wsx2ctl.exe vm-plan xbox-dev
```

WSX 1's non-virtualized implementation is maintained separately on branch `wsx-1`. This branch contains WSX 2 and its shared host foundation.
