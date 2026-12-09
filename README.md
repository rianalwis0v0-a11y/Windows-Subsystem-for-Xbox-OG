# WSX — Windows Subsystem for Xbox

**WHP Backend Preview 0.3.0**

WSX is an independent experimental Windows-hosted project exploring two generations of Xbox compatibility:

- **WSX 1** — Xbox application/API compatibility subsystem.
- **WSX 2** — a virtualized environment intended to execute an actual, authorized original Xbox kernel.

## Architecture

```text
Windows NT host
└── WSX host runtime
    ├── C-compatible manager API
    ├── lifecycle manager + structured logging
    ├── generic WHP backend [partition + memory-map smoke test]
    ├── WSX 1 — API compatibility [future]
    └── WSX 2 — guest-kernel environment [future]
        ├── guest CPU initialization and execution [future]
        ├── virtual Xbox hardware [future]
        └── authorized firmware provider boundary [future]
```

## What's in 0.3.0 preview

- C++20 lifecycle manager and C-compatible API.
- Host command-line utility: `wsxctl demo`, `wsxctl whp-info`, and `wsxctl whp-smoke`.
- Structured UTC logging.
- C++ lifecycle, C API, and WHP backend availability tests.
- Native WHP backend on 64-bit Windows; unsupported-platform stub elsewhere.
- WHP smoke test creates a one-vCPU partition, maps one 4 KiB guest page, creates the vCPU, and releases resources.

The WHP smoke test does **not** execute guest instructions. It does not load, validate, or execute an Xbox kernel. It does not emulate an Xbox motherboard, GPU, firmware, BIOS, or peripherals. WHP is a CPU virtualization API, not a complete Xbox emulator.

## Build (Windows PowerShell)

Requires CMake 3.20+, a 64-bit C/C++ compiler, and a Windows SDK containing `WinHvPlatform.h` and `WinHvPlatform.lib`.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\wsxctl.exe demo
.\build\Release\wsxctl.exe whp-info
.\build\Release\wsxctl.exe whp-smoke
```

The WHP commands require the Windows Hypervisor Platform API and a running Windows hypervisor. Runtime availability is detected; it is not assumed. The smoke command may fail cleanly when WHP is disabled or unavailable.

For single-configuration generators, executables may be under `build\` directly.

## Repository layout

- `common/runtime/` — lifecycle manager and logger.
- `common/api/` — C-facing manager API.
- `common/hypervisor/` — WHP backend and platform stub.
- `tools/` — host utilities.
- `tests/` — host-side tests.
- `wsx1/` — future API compatibility implementation.
- `wsx2/` — future actual-kernel virtualization environment.
- `docs/` — architecture, roadmap, and WHP backend notes.

## Source provenance

Only independently authored code and lawfully usable references may be added. Do not import leaked Xbox source or proprietary Microsoft code. Do not commit Xbox BIOS, firmware, kernel binaries, or other proprietary assets. Third-party components must retain their own licenses and notices.

## License and trademarks

Original WSX-authored code is licensed under the MIT License in this repository. This does not grant rights to Microsoft/Xbox proprietary materials or trademarks. Windows and Xbox are trademarks of their respective owners. WSX is not affiliated with or endorsed by Microsoft.
