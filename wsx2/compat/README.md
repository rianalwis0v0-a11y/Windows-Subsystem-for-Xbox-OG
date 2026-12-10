# WSX2 compatibility subsystem

This directory carries forward WSX1's guest API registry as the initial
Xbox-compatibility foundation for WSX2.

The registry maps Xbox library/ordinal pairs to WSX-owned host handlers. It is
metadata and dispatch infrastructure only: it does not yet load XBE files,
execute OXOS binaries, emulate privileged x86 instructions, or implement the
registered Xbox APIs.

The shared lifecycle manager and C API remain in `common/`; WSX2 reuses them
rather than duplicating the WSX1 runtime. The experimental WSX1 WDM driver is
not copied because its current version-query-only interface provides no Xbox
compatibility functionality and should not be treated as a required WSX2
execution component.

Next implementation stages:
1. Define the OXOS/Xbox execution image and entry ABI from the upstream OXOS
   source and build artifacts.
2. Add a real x86 execution backend and privileged-operation handling.
3. Implement Xbox kernel export handlers with explicit unsupported results.
4. Connect those handlers to host services and the Xbox device-compatibility
   layer.
