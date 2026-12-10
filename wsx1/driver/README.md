# WSX 1 kernel-mode driver (protocol v1.1)

This is an independently authored Windows WDM control driver. It is **not**
Microsoft's LXCore/LxCore driver and contains no copied WSL implementation.

## Current scope

- Creates a secured control device at `\\Device\\WSX1`.
- Exposes the DOS path `\\.\\WSX1`.
- Restricts device access to LocalSystem and built-in Administrators.
- Implements one buffered IOCTL: `IOCTL_WSX1_QUERY_VERSION`.
- Rejects unexpected input on the version query and rejects every unknown IOCTL.
- Uses a shared, fixed-width Windows `ULONG` protocol structure.
- Exposes no arbitrary kernel memory, physical-device, port-I/O, or kernel-call interface.

The Windows user-mode client opens the device, validates the complete response
size and protocol major version, and reports the negotiated version/capabilities.
It does not install or start the driver.

## Build requirements

Build on Windows with Visual Studio and a matching Windows Driver Kit (WDK)
installed. Open `WSX1Driver.vcxproj`, select x64, and build Debug or Release.
The ordinary cross-platform CMake project builds the user-mode client and
protocol-layout test, but intentionally does not compile the kernel driver.
The WDK driver build has not yet been verified by CI.

## Safety and installation

Do not install an experimental kernel driver on a daily-use machine. First use
a disposable Windows test VM with snapshots and kernel debugging enabled.
Windows kernel drivers require an appropriate signing/test-signing setup;
Secure Boot and platform policy may prevent test-signed drivers from loading.
Do not disable security controls on a primary PC to load this prototype.

The project currently provides source and a build project only. It does not
provide an installer, service registration script, or production signing.

## Protocol v1.1

The client opens `\\.\\WSX1` with read access and calls
`DeviceIoControl` using `IOCTL_WSX1_QUERY_VERSION`. The response contains
four 32-bit fields: structure size, protocol major, protocol minor, and
capability bits. Major version 1 is the compatibility boundary; minor version
1 adds no new IOCTL and retains the original version-query operation.

A Windows CI test checks the IOCTL encoding and the response structure's
size/field offsets. This validates the user-mode ABI definition, not a live
kernel round trip.

## Explicit non-goals

This driver does **not** yet implement Xbox system calls, Xbox kernel exports,
XBE execution, CPU translation, graphics, audio, storage, or networking.
The next stage is a narrowly scoped request protocol for concrete WSX runtime
services—not a generic syscall trampoline.
