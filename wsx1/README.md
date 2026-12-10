# WSX 1 — Lightweight compatibility runtime

WSX 1 is the non-virtualized edition for low-power Windows PCs.

Its execution model is a native Windows-hosted compatibility runtime, not a VM. It will implement Xbox application/API compatibility and XBE execution directly through WSX-managed host services.

Current branch foundation:
- Logical lifecycle manager
- C-compatible API
- Structured logger
- Lifecycle and C API tests

Not implemented yet: Xbox API coverage, XBE loading/execution, graphics, audio, storage, and networking compatibility.
