# WSX 1 — Lightweight compatibility runtime

WSX 1 is the native Windows-hosted Xbox compatibility runtime for systems that
do not need the WSX2 hardware-assisted execution environment.

## Current foundation
- Shared lifecycle manager and C-compatible API.
- Xbox library/ordinal registry with validated guest-call dispatch.
- Explicit dispatch results for success, invalid arguments, unsupported
  exports, and handler failures.
- Initial Windows WDM control-driver protocol prototype.

The compatibility registry is the first executable API-dispatch component:
handlers receive a decoded guest-call frame and return an explicit status.
Unknown exports are reported as unsupported; WSX does not silently fake
successful calls. The caller is responsible for safely decoding guest ABI
arguments before constructing a call frame.

Still not implemented: XBE loading, x86 instruction execution, privileged
kernel operation handling, a complete Xbox kernel export set, graphics/NV2A,
audio, storage, input, and networking. The WDM driver currently only reports
its protocol version and is not part of the portable CMake build.

See [the compatibility architecture](docs/WSL1_ARCHITECTURE_ADAPTATION.md) and
[driver documentation](driver/README.md).
