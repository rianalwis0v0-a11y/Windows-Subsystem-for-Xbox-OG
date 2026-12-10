# WSX 2: WSL 2 architecture adaptation
WSX independently adapts public architectural concepts from Microsoft/WSL; it does not depend on an installed WSL distribution or private WSL services.

## Public files inspected
- `src/windows/service/exe/WslCoreVm.cpp`: utility-VM lifecycle, kernel selection, initialization and failure reporting.
- `src/windows/common/HcsVirtualMachineBackend.cpp`: HCS VM configuration, processor/memory requests and device configuration.
- `src/windows/common/hcs_schema.h`: typed serialization model for HCS compute-system configuration.

These contain Linux- and WSL-specific policy and are not drop-in WSX files. WSX does not inherit WSL rootfs, initrd, Plan 9 filesystem sharing, distro registry state or WSL telemetry.

## Mapping
| WSL concept | WSX 2 boundary |
|---|---|
| WslCoreVm | WSX VM manager (planned) |
| HCS VM backend | WHP initially; HCS may be optional |
| Linux kernel selection | OXOS guest image |
| Linux/virtio device policy | Xbox virtual-device models |
| WSL configuration | WSX VM blueprint |
| Host/guest channels | Versioned WSX integration protocol |

WHP provides virtualization primitives, not an Xbox chipset. WSX owns virtual chipset/device models. The existing WHP smoke test does not boot a guest. The blueprint model is declarative; JSON parsing, persistent VM lifecycle, guest boot and Xbox device implementations remain future work.

## Licensing
Microsoft/WSL is MIT-licensed but contains third-party components with separate notices and licenses. Any later copied source must retain its original copyright and applicable license. This initial adaptation is independently authored and does not transplant Microsoft source files.