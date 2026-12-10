# WSX 0.4.0 — Utility VM Foundation Preview

**Date:** 2026-12-10

## Added
- Utility VM configuration model with validated name, memory, and vCPU limits.
- Default development profile: 256 MiB RAM and one virtual processor.
- Versioned host/guest message envelope with Control, Storage, Display, Input, and Audio channels.
- `wsxctl vm-plan <name>` to validate and print a VM plan.
- CTest coverage for VM configuration validation and protocol header defaults.
- Architecture documentation describing the WSL-inspired utility VM concept and WHP backend choice.

## Scope and limitations
- No actual persistent VM is created by `vm-plan`.
- The WHP partition smoke test remains short-lived and does not execute guest instructions.
- No Windows service, guest transport, virtual Xbox devices, firmware, BIOS, or Xbox kernel boot is implemented.
- WSL/WSA private implementation details are not reused.

This is a source milestone, not a formal GitHub Release or a bootable Xbox runtime.
