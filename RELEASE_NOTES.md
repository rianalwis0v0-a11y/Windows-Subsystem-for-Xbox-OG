# WSX 0.2.0 — Host Runtime Preview

**Date:** 2026-12-09

## Added
- C-compatible manager API under `common/api/`.
- Host command-line utility `wsxctl` with a lifecycle demo.
- Structured UTC logging to standard error.
- C API smoke test alongside the C++ lifecycle test.
- C and C++ enabled in the CMake project.

## Scope and limitations
- Container operations update logical in-memory state only.
- Staging a kernel records a path; it does not open or execute a kernel binary.
- The CLI demo uses a placeholder path and executes no guest code.
- No WHP backend, Xbox virtual hardware, firmware, BIOS, or Xbox kernel is included.
- Build and test execution have not yet been verified in CI.

This is a development preview, not a bootable Xbox runtime.
