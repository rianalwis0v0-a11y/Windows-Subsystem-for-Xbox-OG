# WSX utility VM architecture

## Goal

WSX 2 uses a managed, lightweight guest environment inspired by the WSL 2
utility-VM model. Windows remains the host; an isolated guest environment will
eventually run an independently licensed Xbox-compatible kernel such as OXOS,
subject to separate source, license, and compatibility review.

## Important implementation choice

WSL's internal utility-VM plumbing is not a public WSX API. WSX must not depend
on private WSL services or undocumented WSL binaries.

WSX uses a backend boundary. The initial custom-virtual-platform target is
Windows Hypervisor Platform (WHP), because WSX will need a user-mode VMM to
model Xbox-specific memory, interrupts, storage, display, audio, and GPU
devices. WHP supplies CPU virtualization primitives; it does not supply an
Xbox motherboard or those devices.

A conventional Hyper-V-managed VM may be useful for generic guest experiments,
but it is not assumed to provide the custom Xbox device model WSX needs.

## Layers

1. **WSX host manager** — creates, inspects, starts, stops, and destroys named
   WSX instances. Persistent metadata and a Windows service are future work.
2. **VM configuration** — memory, virtual processor count, backend selection,
   and guest identity. The initial profile is deliberately small (256 MiB,
   one vCPU; configuration limits are 64–1024 MiB and one or two vCPUs).
3. **Hypervisor backend** — WHP partition, guest memory, virtual processors,
   register state, and bounded execution. Only the earlier partition/memory/
   vCPU smoke test exists today.
4. **Virtual Xbox platform** — future device models for interrupts, timers,
   storage, display/NV2A, and audio.
5. **Guest integration** — a versioned message envelope with Control, Storage,
   Display, Input, and Audio channels. The current header is a protocol
   definition only; no transport or guest agent is implemented.

## Current milestone boundary

The new configuration validator and protocol header are host-side foundations.
They do not create a VM, allocate guest memory, start a hypervisor partition,
run a guest CPU, load a kernel, or communicate with a guest. The WHP smoke
command remains a separate short-lived partition test.

## Next implementation steps

- Add a persistent WSX instance registry and lifecycle manager.
- Implement a Windows host service with explicit start/stop semantics.
- Turn the WHP proof of concept into a persistent partition object with safe
  cleanup and guest register setup.
- Add bounded guest instruction execution and tests on a WHP-enabled Windows
  machine.
- Implement a transport behind the versioned guest-integration protocol.
- Add virtual devices only after generic guest execution works.
- Integrate OXOS only after independently verifying its repository, license,
  provenance, build process, and PC-HAL requirements.

No leaked Xbox source, proprietary Microsoft code, BIOS, firmware, or kernel
binary may be added without clear authorization and rights.
