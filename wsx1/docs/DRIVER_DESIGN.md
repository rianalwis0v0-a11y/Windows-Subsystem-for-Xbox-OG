# WSX 1 driver architecture

## Boundary

WSX 1 is a native Windows-hosted compatibility runtime, not a virtual machine.
The user-mode runtime owns XBE parsing/loading, Xbox API/ordinal dispatch, and
host-service integration. The kernel driver is a privileged support component
with a narrow, versioned IOCTL boundary.

The initial driver creates a secured control device and reports the protocol
version. The Windows user-mode `DriverClient` opens the device and performs
that version query. This validates the basic communication path without
claiming Xbox compatibility.

## Planned responsibilities (not implemented)

Potential future kernel responsibilities must be justified individually and
kept minimal. Candidate areas include controlled memory-management support and
synchronization primitives where documented Windows interfaces are insufficient.
The driver must not expose arbitrary kernel memory access, arbitrary physical
memory mapping, arbitrary port I/O, or a generic "execute kernel operation"
IOCTL.

Xbox API compatibility should remain in user mode wherever possible. A Windows
driver is not automatically a Linux-style syscall translation layer; WSX must
define which Xbox guest operations require kernel support and how those
operations map safely onto supported Windows mechanisms.

## Initial IOCTL contract

- Device: `\\Device\\WSX1`
- Win32 path: `\\.\\WSX1`
- Access: LocalSystem and built-in Administrators, enforced by the device SDDL.
- Transfer method: `METHOD_BUFFERED`.
- Implemented request: `IOCTL_WSX1_QUERY_VERSION`.
- All unknown requests fail with `STATUS_INVALID_DEVICE_REQUEST`.

No XBE-supplied pointer is currently accepted by the driver. Future requests
must validate lengths, versions, integer overflow, access rights, and all
user-buffer boundaries before acting.

## Build and verification

The WDM driver is a separate WDK/MSBuild target in `wsx1/driver`. The
user-mode client is compiled into WSX 1 on Windows and is excluded on
non-Windows hosts. Portable CI does not provide the WDK; a dedicated Windows
WDK build-and-test job remains necessary.
