# WSX 2 — Xbox compatibility execution environment

WSX 2 reuses WSX1's compatibility-runtime foundation and adds an optional
hardware-assisted execution backend where the OXOS/Xbox execution requirements
need it. It is not intended to boot a general-purpose PC guest.

This branch contains:
- Shared host lifecycle manager, C API, and logger carried forward from WSX1.
- WSX1's guest API/ordinal registry, now built as part of WSX2.
- WHP backend and platform stub for the CPU execution path.
- VM-like execution configuration and resource blueprint scaffolding.
- Guest/host integration protocol definitions.
- OXOS boot metadata contract; actual image loading and execution are not yet
  implemented.

The compatibility registry maps Xbox library/ordinal imports to WSX-owned
handlers. It is still dispatch metadata, not a complete Xbox API implementation
or binary executor. See [the compatibility subsystem](compat/README.md).

Current limitations:
- WHP smoke testing does not execute guest instructions.
- The current backend/configuration scaffolding does not yet launch OXOS.
- No Xbox chipset/device models, NV2A translation, guest transport, or firmware
  are implemented.
- The OXOS boot contract is not a loader: WSX2 still needs the OXOS repository's
  real boot ABI and build artifact before it can load or execute the kernel.
- OXOS binary distribution requires license and provenance review.

WSL source review and licensing notes: [UPSTREAM_WSL2_SOURCE.md](../docs/UPSTREAM_WSL2_SOURCE.md).
OXOS integration requirements: [OXOS_BOOT_REQUIREMENTS.md](boot/OXOS_BOOT_REQUIREMENTS.md).

WSX 1 remains separately maintained on branch `wsx-1`; WSX2 reuses its
compatibility foundation without changing that branch.
