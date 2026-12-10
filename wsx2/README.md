# WSX 2 — Virtualized Xbox environment

WSX 2 is for PCs capable of running a hardware-virtualized guest, such as systems that can run WSL 2.

This branch contains:
- Shared host lifecycle manager, C API, and logger.
- WHP backend and platform stub.
- Utility VM configuration model.
- Guest/host integration protocol definitions.
- WHP and configuration tests.

Current limitations:
- WHP smoke testing does not execute guest instructions.
- VM configuration is validated but no persistent VM is created.
- No Xbox chipset/device models, NV2A translation, guest transport, firmware, or OXOS boot path are implemented.
- OXOS binary distribution requires license and provenance review.

WSX 1 is maintained separately on branch `wsx-1` for low-power systems without VM overhead.
