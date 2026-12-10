# WSX 2 — Virtualized Xbox environment

WSX 2 is for PCs capable of running a hardware-virtualized guest, such as systems that can run WSL 2.

This branch contains:
- Shared host lifecycle manager, C API, and logger.
- WHP backend and platform stub.
- Utility VM configuration model.
- Guest/host integration protocol definitions.
- WHP, configuration, and OXOS boot-metadata tests.
- WSX-owned VM backend interface based on the backend-independent design pattern reviewed in public WSL source.
- OXOS boot metadata contract; actual image loading and execution are not yet implemented.

Current limitations:
- WHP smoke testing does not execute guest instructions.
- VM configuration is validated but no persistent VM is created.
- No Xbox chipset/device models, NV2A translation, guest transport, or firmware are implemented.
- The OXOS boot contract is not a loader: WSX2 still needs the OXOS repository/build artifact and its real boot ABI before it can load or execute the kernel.
- OXOS binary distribution requires license and provenance review.

WSL source review and licensing notes: [UPSTREAM_WSL2_SOURCE.md](docs/UPSTREAM_WSL2_SOURCE.md). OXOS integration requirements: [OXOS_BOOT_REQUIREMENTS.md](boot/OXOS_BOOT_REQUIREMENTS.md).

WSX 1 is maintained separately on branch `wsx-1` for low-power systems without VM overhead.
