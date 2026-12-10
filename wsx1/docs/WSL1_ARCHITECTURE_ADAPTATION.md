# WSX 1: compatibility architecture

WSX 1 is a native Windows-hosted compatibility runtime. It decodes Xbox guest
interfaces and dispatches supported calls to WSX-owned handlers and host
services; it does not boot a general-purpose guest operating system.

## Implemented dispatch foundation
- `GuestApiRegistry` keys exports by library name and ordinal.
- Function and data exports are distinct types. Function exports are dispatched
  only through handlers; data exports resolve to a guest virtual address.
- `GuestCallFrame` carries decoded argument values, result and guest status.
- Per-export argument-count bounds are checked before handler invocation.
- Exports without handlers remain explicitly unsupported.
- `decode_kernel_thunk` recognizes the high-bit ordinal marker and zero
  terminator in the XBE kernel thunk table; malformed entries are rejected.

## Not implemented
- Full XBE parsing, section mapping, TLS setup, import patching, and launch.
- Guest x86 execution, privilege transitions, interrupt/timer handling.
- A complete versioned xboxkrnl/XAPI export catalogue and real handlers.
- Host graphics/NV2A, audio, storage, input, and networking adapters.

Do not infer function signatures from ordinal names. Each implementation must
record its target XDK/kernel ABI, calling convention, argument layout, guest
memory validation, side effects, and error behavior before it is marked
implemented. Never report success for an unimplemented export.

WSX2 mirrors this dispatch layer. Keep export metadata and behavior identical
between editions; only the execution backend should differ.

WSL is an architectural reference only. WSX is independently implemented;
do not use leaked or unauthorized source.
