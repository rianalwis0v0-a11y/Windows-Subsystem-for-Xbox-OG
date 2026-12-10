# WSX 1 — Lightweight compatibility runtime

WSX 1 is the non-virtualized edition for low-power Windows PCs. Its execution
model is a native Windows-hosted compatibility runtime, not a VM.

## Current foundation
- Logical lifecycle manager and C-compatible API
- Structured logger and lifecycle/C API tests
- Xbox library/ordinal registry (dispatch metadata only)
- Initial Windows WDM kernel-driver source and versioned IOCTL boundary

The driver currently creates a secured control device and reports its protocol
version. It does **not** yet implement Xbox system calls, Xbox kernel exports,
XBE loading/execution, CPU translation, graphics, audio, storage, or networking.
See [the driver README](driver/README.md) and
[driver architecture notes](docs/DRIVER_DESIGN.md).

The driver is a separate Windows WDK project and is not part of the portable
CMake build. Do not load this experimental driver on a primary PC; use a
disposable test VM and an appropriate test-signing setup.
