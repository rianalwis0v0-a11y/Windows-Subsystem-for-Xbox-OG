# WSX 1 — Lightweight compatibility runtime

WSX 1 is the native Windows-hosted Xbox compatibility runtime for systems that
do not need WSX2's hardware-assisted execution environment.

## Compatibility foundation
- Shared lifecycle manager and C-compatible API.
- Xbox library/ordinal registry with validated guest-call dispatch.
- Typed function versus data exports; data exports resolve to guest virtual
  addresses and are never invoked as host functions.
- XBE kernel-thunk decoding (ordinal marker and zero terminator).
- Explicit unsupported status for known exports without an implementation.
- Initial Windows WDM control-driver protocol prototype.

The registry is dispatch infrastructure, not a complete Xbox API set. It
does not yet load XBE images, execute guest x86 instructions, handle privileged
kernel operations, or implement graphics/NV2A, audio, storage, input, or
networking. Do not register placeholder handlers that return fake success.

See [the compatibility architecture](docs/WSL1_ARCHITECTURE_ADAPTATION.md) and
[driver documentation](driver/README.md).
