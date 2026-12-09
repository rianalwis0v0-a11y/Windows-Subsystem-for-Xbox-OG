# WSX — Windows Subsystem for Xbox

**Host Runtime Preview 0.2.0**

WSX is an independent experimental Windows-hosted project exploring two generations of Xbox compatibility:

- **WSX 1** — Xbox application/API compatibility subsystem.
- **WSX 2** — a virtualized environment intended to execute an actual, authorized original Xbox kernel.

## Architecture

```text
Windows NT host
└── WSX host runtime
    ├── C-compatible manager API
    ├── lifecycle manager + structured logging
    ├── WSX 1 — API compatibility [future]
    └── WSX 2 — guest-kernel environment [future]
        ├── WHP execution backend [planned]
        ├── guest memory and CPU state [planned]
        ├── virtual hardware [planned]
        └── firmware provider boundary [planned]
```

## What's in 0.2.0

- C++20 lifecycle manager.
- C-compatible API in `common/api/wsx.h`.
- Host command-line demo: `wsxctl demo`.
- Structured UTC log records.
- C++ lifecycle and C API tests.
- CMake build for C and C++.

The manager currently tracks logical state only. Staging a kernel records a path; it does not open, validate, load, or execute that file. The CLI demo uses a placeholder filename and executes no guest code. WHP and Xbox hardware are not implemented.

## Build (Windows PowerShell)

Requires CMake 3.20+ and a C/C++ compiler such as Visual Studio Build Tools.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\wsxctl.exe demo
```

For single-configuration generators, the executable may be under `build\wsxctl.exe`.

## Repository layout

- `common/runtime/` — lifecycle manager and logger.
- `common/api/` — stable C-facing API.
- `tools/` — host utilities.
- `tests/` — host-side tests.
- `wsx1/` — future API compatibility implementation.
- `wsx2/` — future actual-kernel virtualization environment.
- `docs/` — architecture and roadmap.

## Source provenance

Only independently authored code and lawfully usable references may be added. Do not import leaked Xbox source or proprietary Microsoft code. Do not commit Xbox BIOS, firmware, kernel binaries, or other proprietary assets. Third-party components must retain their own licenses and notices.

## License and trademarks

Original WSX-authored code is licensed under the MIT License in this repository. This does not grant rights to Microsoft/Xbox proprietary materials or trademarks. Windows and Xbox are trademarks of their respective owners. WSX is not affiliated with or endorsed by Microsoft.
