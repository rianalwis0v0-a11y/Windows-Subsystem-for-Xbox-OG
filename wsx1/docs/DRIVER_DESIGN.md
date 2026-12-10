# WSX 1 kernel-driver architecture

## Boundary

WSX 1 is a native Windows-hosted compatibility runtime, not a virtual machine.
The user-mode runtime owns XBE parsing/loading, Xbox API/ordinal dispatch, and
host-service integration. The kernel driver is a privileged support component
with a narrow, versioned IOCTL boundary.

The driver currently exposes protocol negotiation and a bounded nonce ping.
The ping verifies request/response transport through a buffered IOCTL, not
Xbox compatibility or execution.

## Responsibilities

Potential future kernel responsibilities must be justified individually and
kept minimal. Xbox API compatibility should remain in user mode wherever
possible. A Windows driver is not automatically a Linux-style syscall
translation layer; WSX must define which Xbox guest operations genuinely
require kernel support and map them onto documented Windows mechanisms.

The driver must not expose arbitrary kernel memory access, arbitrary physical
memory mapping, arbitrary port I/O, or a generic kernel-operation trampoline.

## IOCTL contract (protocol 1.2)

- Device: `\\Device\\WSX1`
- Win32 path: `\\.\\WSX1`
- Access: LocalSystem and built-in Administrators, enforced by device SDDL.
- Transfer method: `METHOD_BUFFERED`.
- Requests: `IOCTL_WSX1_QUERY_VERSION` and `IOCTL_WSX1_PING`.
- Query accepts no input and requires a complete output structure.
- Ping requires an exact-size input, zero reserved field, and full output buffer.
- All response byte counts and structure sizes are checked by the client.
- Unknown requests fail with `STATUS_INVALID_DEVICE_REQUEST`.

No XBE-supplied pointer is accepted or retained by the driver. Future requests
must validate lengths, versions, integer overflow, access rights, and all
user-buffer boundaries before acting.

## Verification

Windows CI builds the user-mode client and checks protocol constants/layout.
Portable CI covers runtime tests. The WDM driver is a separate WDK/MSBuild
target and still requires a dedicated WDK build plus isolated VM load/IOCTL
smoke test before it can be considered verified.
