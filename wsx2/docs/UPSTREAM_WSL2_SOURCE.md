# WSL source study and WSX2 adaptation

## Upstream repositories

- WSL host/runtime source: https://github.com/microsoft/WSL (MIT license at the repository root).
- WSL2 Linux kernel: https://github.com/microsoft/WSL2-Linux-Kernel (Linux kernel licensing; not an MIT project).

WSL's own README describes the second repository as the Linux kernel shipped with WSL. WSX2 is not a Linux distribution, so importing that kernel would not make WSX2 boot OXOS.

## Relevant WSL host-side modules reviewed

- `src/windows/service/exe/WslCoreVm.cpp`: VM creation and initialization flow, kernel selection, and failure handling.
- `src/windows/common/IVirtualMachineBackend.h`: backend-independent VM contract and resource request types.
- `src/windows/common/VirtualMachineBackend.cpp`: backend factory and common validation.
- `src/windows/common/HcsVirtualMachineBackend.h/.cpp`: HCS-specific implementation.

These files are coupled to WSL's Windows SDK projections, WIL, HCS schemas, device-host ABI, security/token model, networking, and Linux guest assumptions. Copying them wholesale would not compile in WSX2 and would pull in a large dependency graph.

## WSX2 port

WSX2 keeps the architecture, not WSL's Linux-specific implementation:
- `wsx2/host/virtual_machine_backend.hpp` defines a WSX-owned backend interface.
- WHP remains the initial backend; WSL's HCS backend is not copied or silently substituted.
- OXOS is the guest kernel target. Linux kernel, initrd, rootfs, Plan 9 filesystem, and distro registration are not part of the WSX2 boot contract.
- Xbox-specific chipset and device models remain WSX-owned components.

## Licensing and attribution

The WSL repository is MIT-licensed, but its NOTICE file identifies third-party material with separate licenses. Any future source-file import must preserve that file's copyright/license header and comply with all applicable third-party notices. The WSL2 Linux kernel has separate Linux kernel licensing requirements. WSX2 must not relabel upstream code as original WSX code.

No Microsoft source files have been copied into this commit; the new interface is independently authored for WSX2.
