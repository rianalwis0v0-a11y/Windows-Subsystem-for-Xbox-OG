# WSX 1 — Lightweight Xbox Compatibility Runtime

WSX 1 targets low-power Windows systems that cannot reasonably run a virtual machine.

## Design

- Native Windows-hosted compatibility runtime; no guest VM or hypervisor.
- Shared lifecycle manager, C API, and logging foundation.
- Future independently implemented Xbox API compatibility and XBE execution components.
- Host CPU, memory, graphics, audio, storage, and networking integration where appropriate.

WSX 1 is not an Xbox kernel emulator yet. The current lifecycle manager stages a path as metadata and does not load or execute an XBE or guest kernel.

## Build

Requires CMake 3.20+ and a C/C++20 compiler.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\wsx1ctl.exe demo
```

## Scope

This branch contains only the non-virtualized WSX 1 foundation. Virtual-machine, WHP, guest-kernel, and virtual-chipset work belongs on the `wsx-2` branch.

Original WSX code is MIT-licensed. Third-party code and assets must retain their own licenses. No leaked or unauthorized Xbox source or proprietary firmware may be added.
