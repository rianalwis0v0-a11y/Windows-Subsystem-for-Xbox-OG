# WSX 2 Windows Hypervisor Platform backend

The initial WHP milestone verifies the host API and the basic lifetime of a
virtual partition. It is not yet a guest-running virtual machine.

## Commands

Run from the build output directory:

- `wsx2ctl whp-info` checks whether the Windows hypervisor is present.
- `wsx2ctl whp-smoke` creates a one-vCPU partition, allocates and maps one
  4 KiB guest-physical page, creates virtual processor 0, and releases all
  resources.
- `wsx2ctl demo` exercises the shared host lifecycle manager.

A successful smoke test proves only that this basic WHP partition and
memory-mapping lifecycle works. It does not run guest instructions, load a
kernel, emulate an Xbox device, or provide Xbox firmware.

## Requirements

- 64-bit Windows.
- Windows Hypervisor Platform feature/API available.
- Hardware virtualization enabled in firmware and the Windows hypervisor
  running. Availability is detected at runtime.
- A Windows SDK containing `WinHvPlatform.h` and `WinHvPlatform.lib`.

Non-Windows and non-64-bit builds compile a stub backend. It reports
`unsupported-platform`; this is expected and allows portable CI to test the
WSX2 configuration and host-side code.

## Native API sequence

1. `WHvGetCapability(WHvCapabilityCodeHypervisorPresent)`
2. `WHvCreatePartition`
3. `WHvSetPartitionProperty(WHvPartitionPropertyCodeProcessorCount, 1)`
4. `WHvSetupPartition`
5. Allocate one 4 KiB host page and map it with `WHvMapGpaRange` at GPA 0.
6. Create virtual processor 0.
7. Delete the vCPU, unmap GPA, free host memory, and delete the partition.

The next virtualization milestone is controlled guest register initialization
and a bounded guest instruction-execution test on a WHP-enabled Windows
machine. Only after that should WSX begin wiring Xbox virtual devices.

References: [Microsoft WHP API overview](https://learn.microsoft.com/en-us/virtualization/api/hypervisor-platform/hypervisor-platform),
[WHvCreatePartition](https://learn.microsoft.com/en-us/virtualization/api/hypervisor-platform/funcs/whvcreatepartition),
[WHvSetPartitionProperty](https://learn.microsoft.com/en-us/virtualization/api/hypervisor-platform/funcs/whvsetpartitionproperty).
