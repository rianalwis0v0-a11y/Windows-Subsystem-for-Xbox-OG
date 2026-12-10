# WSX Windows Hypervisor Platform backend (0.3.0 preview)

The first WHP milestone is intentionally small: detect WHP and prove that WSX
can create and tear down a generic one-vCPU partition.

## Commands

- `wsxctl whp-info` reports whether the Windows hypervisor is present.
- `wsxctl whp-smoke` creates a one-vCPU partition, allocates and maps one
  4 KiB guest-physical page, creates virtual processor 0, and releases every
  resource.

The smoke test does **not** run guest instructions, load a kernel, emulate an
Xbox device, or provide Xbox firmware. A successful result proves only that
the basic WHP partition and memory-mapping lifecycle works.

## Requirements

- 64-bit Windows.
- Windows Hypervisor Platform feature/API available.
- Hardware virtualization enabled in firmware and the Windows hypervisor
  running. Availability is detected at runtime; it is not assumed.
- A Windows SDK containing `WinHvPlatform.h` and `WinHvPlatform.lib`.

Non-Windows and non-64-bit builds compile a stub backend that reports
`unsupported-platform`.

## API sequence

1. `WHvGetCapability(WHvCapabilityCodeHypervisorPresent)`
2. `WHvCreatePartition`
3. `WHvSetPartitionProperty(WHvPartitionPropertyCodeProcessorCount, 1)`
4. `WHvSetupPartition`
5. `VirtualAlloc` one 4 KiB page and `WHvMapGpaRange` at GPA 0
6. `WHvCreateVirtualProcessor` for VP 0
7. Delete VP, unmap GPA, free host memory, and delete partition

The next milestone must add controlled guest register initialization and a
bounded instruction-execution test before any Xbox-specific work begins.

References: [Microsoft WHP API overview](https://learn.microsoft.com/en-us/virtualization/api/hypervisor-platform/hypervisor-platform),
[WHvCreatePartition](https://learn.microsoft.com/en-us/virtualization/api/hypervisor-platform/funcs/whvcreatepartition),
[WHvSetPartitionProperty](https://learn.microsoft.com/en-us/virtualization/api/hypervisor-platform/funcs/whvsetpartitionproperty).
