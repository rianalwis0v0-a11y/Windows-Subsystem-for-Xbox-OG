# WSX 1 kernel-driver architecture

## Boundary

WSX 1 is a native Windows-hosted compatibility runtime, not a virtual machine.
The user-mode runtime owns XBE parsing/loading, Xbox API/ordinal dispatch, and
host-service integration. The kernel driver is a privileged support component
with a narrow, versioned IOCTL boundary.

The initial driver creates a secured control device and reports protocol
version/capabilities. The Windows user-mode `DriverClient` opens the device
and validates that response. This validates the basic ABI definition and
communication client, not Xbox compatibility.

## Responsibilities

Potential future kernel responsibilities must be justified individually and
kept minimal. Xbox API compatibility should remain in user mode wherever
possible. A Windows driver is not automatically a Linux-style syscall
translation layer; WSX must define which Xbox guest operations genuinely
require kernel support and map them onto documented Windows mechanisms.

The driver must not expose arbitrary kernel memory access, arbitrary physical
memory mapping, arbitrary port I/O, or a generic "execute kernel operation"
IOCTL.

## IOCTL contract (protocol 1.1)

- Device: `\\Device\\WSX1`
- Win32 path: `\\.\\WSX1`
- Access: LocalSystem and built-in Administrators, enforced by device SDDL.
- Transfer method: `METHOD_BUFFERED`.
- Implemented request: `IOCTL_WSX1_QUERY_VERSION`.
- Query accepts no input and requires a complete output structure.
- Response fields are 32-bit `ULONG` values with asserted size/offsets.
- Unknown requests fail with `STATUS_INVALID_DEVICE_REQUEST`.

No XBE-supplied pointer is accepted by the driver. Future requests must
validate lengths, versions, integer overflow, access rights, and all
user-buffer boundaries before acting.

## Verification

Windows CI builds the user-mode client and checks protocol constants/layout.
Portable CI covers runtime tests. The WDM driver is a separate WDK/MSBuild
target and still requires a dedicated WDK build plus isolated VM load/IOCTL
smoke test before it can be considered verified.
