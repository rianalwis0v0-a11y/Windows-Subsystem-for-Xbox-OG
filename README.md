# WSX — Windows Subsystem for Xbox

**Utility VM Foundation Preview 0.4.0**

WSX is an independent experimental Windows-hosted project exploring two generations of Xbox compatibility:

- **WSX 1** — Xbox application/API compatibility subsystem.
- **WSX 2** — a virtualized environment intended to execute an independently authored or otherwise authorized original Xbox-compatible kernel.

## Architecture

```text
Windows NT host
└── WSX host manager / future Windows service
    ├── Instance lifecycle + configuration
    ├── Host integration protocol
    │   ├── Control
    │   ├── Storage
    │   ├── Display
    │   ├── Input
    │   └── Audio
    └── Hypervisor backend boundary
        └── WHP user-mode VMM [partition smoke test only]
            └── Future Xbox virtual platform
                ├── CPU + memory
                ├── Interrupts + timers
                ├── Storage
                ├── Display / NV2A
                └── Audio
                    └── Future guest kernel (OXOS subject to review)
```

WSX borrows the **managed utility-VM concept** from WSL 2 and the host/guest integration approach used by WSA. It does not reuse private WSL/WSA implementation details. WHP is the initial target for a custom Xbox virtual platform because WSX needs control over emulated devices; WHP itself is not a complete VM manager or Xbox emulator.

## What's in 0.4.0 preview

- Existing logical lifecycle manager and C-compatible API.
- Existing WHP capability probe and one-vCPU partition/memory-map smoke test.
- Utility VM configuration model with validation (default profile: 256 MiB, one vCPU).
- Versioned host/guest message envelope defining Control, Storage, Display, Input, and Audio channels.
- `wsxctl vm-plan <name>` validates and displays a VM plan.
- CMake/CTest coverage for VM configuration.

**Important:** `vm-plan` does not create a VM. The WHP smoke test creates and tears down a short-lived test partition but does not execute guest instructions. No Windows service, persistent VM manager, guest transport, Xbox device model, firmware, BIOS, or Xbox kernel boot is implemented yet.

## Build (Windows PowerShell)

Requires CMake 3.20+, a 64-bit C/C++ compiler, and a Windows SDK containing `WinHvPlatform.h` and `WinHvPlatform.lib`.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\wsxctl.exe vm-plan xbox-dev
.\build\Release\wsxctl.exe whp-info
.\build\Release\wsxctl.exe whp-smoke
```

For single-configuration generators, executables may be under `build\` directly. WHP commands require a Windows host with the Windows hypervisor available.

## Repository layout

- `common/runtime/` — lifecycle manager and logger.
- `common/api/` — C-facing manager API.
- `common/guest/` — utility VM configuration and host/guest protocol contract.
- `common/hypervisor/` — WHP backend and platform stub.
- `tools/` — host utilities.
- `tests/` — host-side tests.
- `wsx1/` and `wsx2/` — future compatibility and guest-runtime work.
- `docs/` — architecture, roadmap, and backend notes.

## Source provenance

Only independently authored code and lawfully usable references may be added. Do not import leaked Xbox source or proprietary Microsoft code. Do not commit Xbox BIOS, firmware, kernel binaries, or other proprietary assets. Third-party components must retain their own licenses and notices.

## License and trademarks

Original WSX-authored code is licensed under the MIT License in this repository. This does not grant rights to Microsoft/Xbox proprietary materials or trademarks. Windows and Xbox are trademarks of their respective owners. WSX is not affiliated with or endorsed by Microsoft.
