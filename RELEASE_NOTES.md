# WSX 0.3.0 — WHP Backend Preview

**Date:** 2026-12-09

## Added
- Runtime detection of Windows Hypervisor Platform on 64-bit Windows.
- Native WHP partition lifecycle smoke test.
- One-vCPU partition configuration.
- One 4 KiB guest physical memory mapping.
- Virtual processor creation and cleanup.
- Non-Windows / non-64-bit stub backend.
- `wsxctl whp-info` and `wsxctl whp-smoke`.
- WHP backend availability test in CTest.
- WHP backend design and API sequence documentation.

## Scope and limitations
- The smoke test creates a partition, maps memory, creates a vCPU, and tears everything down.
- It does not initialize CPU registers or execute guest instructions.
- It does not load or execute an Xbox kernel.
- No Xbox virtual hardware, GPU, firmware, BIOS, or proprietary assets are included.
- The WHP smoke test must be run on a Windows machine with the Windows Hypervisor Platform enabled; CI does not claim to have exercised a live hypervisor partition.

This is a development preview, not a bootable Xbox runtime or a formal GitHub Release.
