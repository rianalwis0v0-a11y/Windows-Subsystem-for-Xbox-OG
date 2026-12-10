# WSX 2 — Virtualized Xbox environment

WSX 2 targets 64-bit Windows systems with hardware virtualization. It uses
Windows Hypervisor Platform (WHP) as the initial CPU-virtualization backend;
WSX itself must implement the Xbox-compatible chipset and devices.

## Current implementation

- Shared host lifecycle manager, C API, and logger.
- WHP capability probe and a short-lived partition/memory/vCPU smoke test.
- Declarative VM blueprint model and validation.
- Utility-VM configuration model.
- Versioned host/guest integration message-header definition.
- CMake build and Windows/Linux CI tests.

## Build and commands

Build with CMake 3.20+ and a C++20 compiler:

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The executable is `wsx2ctl`:

- `wsx2ctl demo` runs the host lifecycle-manager demonstration.
- `wsx2ctl whp-info` reports WHP availability.
- `wsx2ctl whp-smoke` creates and tears down a one-vCPU WHP partition,
  maps one 4 KiB guest page, and creates a vCPU. It does not execute guest code.

## VM blueprint

See [the example blueprint](blueprint/example.wsx.json) and
[the utility-VM design](docs/WSX_UTILITY_VM.md). The current C++ blueprint
model validates in-memory configuration; JSON parsing and blueprint-driven VM
creation are not implemented yet.

## Not implemented yet

- Persistent VM creation, saved state, or guest boot.
- Guest instruction execution and register initialization.
- Xbox chipset, NV2A GPU, MCPX audio, IDE, and Ethernet device models.
- Guest transport/agent, firmware, or OXOS boot integration.
- A production Windows service or persistent instance registry.

WSX 1 remains isolated on branch `wsx-1`. This branch is WSX 2 only.
