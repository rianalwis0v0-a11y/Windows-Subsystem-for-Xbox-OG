# WSX roadmap

## 0.1.0 — Foundation Preview
- [x] Establish WSX 1 / WSX 2 as two generations of one project.
- [x] Add logical container lifecycle manager.
- [x] Add lifecycle state-transition test.
- [ ] CI build and test on Windows.

## 0.2.0 — Host runtime
- [ ] Add structured logging and error reporting.
- [ ] Define stable C-facing manager API.
- [ ] Add configuration and container metadata.

## 0.3.0 — WHP proof of concept (WSX 2)
- [ ] Detect Windows Hypervisor Platform availability.
- [ ] Create and tear down a test partition and vCPU.
- [ ] Map test guest memory and verify a controlled instruction sequence.
- [ ] Keep Xbox-specific hardware out until the generic backend is tested.

## Later
- [ ] Define the authorized firmware and boot handoff contract.
- [ ] Implement guest memory map and interrupt model.
- [ ] Design virtual Xbox hardware interfaces.
- [ ] Develop WSX 1 API compatibility components independently.

A roadmap item is not a claim that the feature exists. The project must not use leaked source or unlicensed proprietary assets.
