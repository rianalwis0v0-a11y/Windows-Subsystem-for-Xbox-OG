# WSX — Windows Subsystem for Xbox

**Foundation Preview 0.1.0**

WSX is an independent experimental Windows-hosted project exploring two generations of Xbox compatibility. Both generations share one codebase:

- **WSX 1** — Xbox application/API compatibility subsystem.
- **WSX 2** — a virtualized environment intended to execute an actual, authorized original Xbox kernel.

## Architecture

```text
Windows NT host
└── WSX container manager
    ├── Common services (runtime, boot coordination, drives)
    ├── WSX 1 (API compatibility)
    └── WSX 2 (guest kernel environment)
        ├── WHP execution backend [planned]
        ├── guest memory and CPU state [planned]
        ├── virtual hardware [planned]
        └── firmware provider boundary [planned]
```

## What's in 0.1.0

- Initial repository architecture and component boundaries.
- A small C++20 container lifecycle manager.
- Lifecycle API: `WSXCreateContainer`, `WSXLoadKernel`, `WSXStartContainer`, `WSXStopContainer`, `WSXDestroyContainer`.
- A test that exercises the manager's state transitions.

**Important:** The lifecycle manager currently tracks logical state only. It does not execute guest instructions, load or boot an Xbox kernel, emulate Xbox hardware, or call WHP. No Xbox firmware, BIOS, kernel, or proprietary binaries are included.

## Build

Requires CMake 3.20+ and a C++20 compiler.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Development generations

- `common/` — shared infrastructure.
- `wsx1/` — future API compatibility implementation.
- `wsx2/` — future actual-kernel virtualization environment.
- `tests/` — host-side tests.

## Source provenance

Only independently authored code and lawfully usable references may be added. Do not import leaked Xbox source or proprietary Microsoft code. Do not commit Xbox BIOS, firmware, kernel binaries, or other proprietary assets. Third-party components must retain their own licenses and notices.

## License and trademarks

Original WSX-authored code is licensed under the MIT License in this repository. This does not grant rights to Microsoft/Xbox proprietary materials or trademarks. Windows and Xbox are trademarks of their respective owners. WSX is not affiliated with or endorsed by Microsoft.
