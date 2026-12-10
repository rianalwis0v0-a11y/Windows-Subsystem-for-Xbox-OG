# OXOS boot integration requirements

WSX2's current WHP smoke test only creates a partition, maps one page, creates a vCPU, and tears it down. It does not execute guest instructions or load a kernel.

Before implementing the real OXOS loader, WSX2 needs the authoritative OXOS source/build output so the loader can match the actual boot ABI. Required facts:

1. OXOS repository and exact branch/commit.
2. Kernel artifact produced by the build (ELF64, PE/COFF, raw binary, or another format).
3. CPU architecture and execution mode at kernel entry (x86, x86-64, protected mode, long mode).
4. Required load address, entry point, and memory map.
5. Whether OXOS expects UEFI services, BIOS boot, Multiboot, a custom boot protocol, or direct kernel entry.
6. Required boot parameters, initrd/modules, ACPI tables, and framebuffer/serial console handoff.
7. Whether the kernel can run under a virtualized PC platform before Xbox chipset devices are implemented.

WSX2 must not label a VM as booted until the vCPU has actually entered the OXOS entry point and an OXOS-originated heartbeat or console marker has been observed.

The current `OxosBootConfig` is only a validated metadata contract. It is not a kernel loader and does not claim to boot OXOS.
