# WSX 1: compatibility architecture

WSX 1 uses a native Windows-hosted compatibility runtime rather than a Linux-
style utility VM. Xbox guest interfaces are decoded at the boundary and mapped
to WSX-owned handlers and Windows host services.

## Implemented foundation
- `GuestApiRegistry` maps an Xbox library/ordinal pair to a named WSX handler.
- `GuestCallFrame` carries already-decoded 64-bit argument values, a result
  slot, and a guest status slot. It never accepts guest-provided host pointers.
- `dispatch` validates the library, ordinal, and argument-frame shape before
  invoking a handler.
- Dispatch returns explicit `Success`, `InvalidArgument`,
  `UnsupportedExport`, or `HandlerFailure` statuses.
- Duplicate exports and registrations without a handler are rejected.

## Not implemented yet
- XBE parsing, image mapping, import-thunk patching, and execution.
- Guest x86 instruction execution and privileged-operation handling.
- A complete Xbox kernel export catalogue and real per-export handlers.
- Host graphics, audio, storage, input, and networking service adapters.

Do not register placeholder handlers that report success. An export should
remain unsupported until its ABI, parameter validation, side effects, and
error behavior are implemented and tested.

## WSX2 reuse
WSX2 carries this compatibility subsystem forward unchanged as the guest API
dispatch layer. WSX2 may provide a different CPU/execution backend, but should
not fork Xbox API semantics. Keep the guest ABI and handler contracts shared
between both editions.

WSL is an architectural reference only. This is an independently implemented
compatibility layer; do not copy unpublished Microsoft code or use leaked
Xbox source.
