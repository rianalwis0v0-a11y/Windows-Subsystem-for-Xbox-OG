# WSX roadmap

## 0.1.0 — Foundation Preview
- [x] Establish WSX 1 / WSX 2 as two generations of one project.
- [x] Add logical container lifecycle manager.
- [x] Add lifecycle state-transition test.

## 0.2.0 — Host Runtime Preview
- [x] Add C-compatible manager API.
- [x] Add host command-line lifecycle demo.
- [x] Add structured UTC logging.
- [x] Add C API smoke test.
- [x] Verify build, tests, and lifecycle demo on Windows and Ubuntu CI.
- [ ] Add persistent container metadata and configuration.

## 0.3.0 — WHP proof of concept (WSX 2)
- [x] Detect Windows Hypervisor Platform availability on 64-bit Windows.
- [x] Create and tear down a one-vCPU test partition.
- [x] Map and unmap one 4 KiB guest-memory page.
- [x] Create and delete a virtual processor.
- [ ] Initialize guest CPU state and execute a bounded test instruction sequence.
- [ ] Verify guest register state after the test instruction sequence.
- [ ] Keep Xbox-specific hardware out until the generic execution backend is tested.

## 0.4.0 — Utility VM foundation
- [x] Define a small utility VM configuration model and validation rules.
- [x] Define versioned host/guest message envelope and logical channels.
- [x] Add `wsxctl vm-plan` to validate/display a configuration without starting a VM.
- [x] Document why WSX uses a backend boundary and WHP for future custom devices.
- [ ] Add persistent instance registry and VM lifecycle manager.
- [ ] Implement Windows host service start/stop and instance supervision.
- [ ] Implement a persistent WHP partition object with robust resource cleanup.
- [ ] Initialize guest CPU registers and execute a bounded guest instruction test.
- [ ] Implement the first host/guest transport.

## Later
- [ ] Implement guest memory map, interrupt controller, and timers.
- [ ] Design virtual Xbox storage, display/NV2A, and audio devices.
- [ ] Review OXOS source provenance, license, build process, and PC-HAL requirements before any integration.
- [ ] Develop WSX 1 API compatibility components independently.

A checked item describes implemented source code, not a claim that it has run on the developer's physical PC. The current WHP backend does not execute guest code. The 0.4.0 VM plan and protocol header are configuration/interface foundations only. The project must not use leaked source or unlicensed proprietary assets.
