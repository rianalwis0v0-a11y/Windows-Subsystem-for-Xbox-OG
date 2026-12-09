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

## Later
- [ ] Define the authorized firmware and boot handoff contract.
- [ ] Implement guest memory map and interrupt model.
- [ ] Design virtual Xbox hardware interfaces.
- [ ] Develop WSX 1 API compatibility components independently.

A checked WHP item describes implemented source code, not a claim that it has run on the developer's physical PC. CI can compile and test the availability interface, but the WHP partition smoke test requires a Windows host with WHP enabled and must be run separately. The current backend does not execute guest code. The project must not use leaked source or unlicensed proprietary assets.
