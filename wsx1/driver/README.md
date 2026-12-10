# WSX 1 kernel-mode driver (protocol v1.2)

This is an independently authored Windows WDM control driver. It is not
Microsoft's LXCore/LxCore driver and contains no copied WSL implementation.

## Current scope

- Creates a secured control device at `\\Device\\WSX1`.
- Exposes the DOS path `\\.\\WSX1`.
- Restricts device access to LocalSystem and built-in Administrators.
- Implements buffered `IOCTL_WSX1_QUERY_VERSION` and `IOCTL_WSX1_PING`.
- Rejects malformed request sizes, nonzero reserved fields, and unknown IOCTLs.
- Uses fixed-width 32-bit and 64-bit protocol fields.
- Exposes no arbitrary kernel memory, physical-device, port-I/O, or kernel-call interface.

The ping request carries a caller-provided 64-bit nonce. The driver returns the
same nonce in a fixed-size response. This is a bounded protocol round-trip
smoke operation; it does not execute guest code or perform privileged Xbox work.

## Build requirements

Build on Windows with Visual Studio and a matching Windows Driver Kit (WDK)
installed. Open `WSX1Driver.vcxproj`, select x64, and build Debug or Release.
The ordinary CMake project builds the user-mode client and ABI layout test,
but intentionally does not compile the kernel driver. The WDK driver build
has not yet been verified by CI.

## Safety and installation

Do not install an experimental kernel driver on a daily-use machine. First use
a disposable Windows test VM with snapshots and kernel debugging enabled.
Windows kernel drivers require an appropriate signing/test-signing setup;
Secure Boot and platform policy may prevent test-signed drivers from loading.
Do not disable security controls on a primary PC to load this prototype.

The project currently provides source and a build project only. It does not
provide an installer, service registration script, or production signing.

## Protocol v1.2

Version query returns structure size, major/minor version, and capability bits.
Ping accepts exactly one `WSX1_PING_INPUT`, requires the declared size to match
and the reserved field to be zero, then returns a fixed-size `WSX1_PING_OUTPUT`.
Both operations use `METHOD_BUFFERED`; no user pointer is retained after the
request completes. The client validates returned byte counts, structure sizes,
status, and the ping nonce.

Windows CI checks protocol sizes, offsets, and IOCTL encodings. These tests
validate the user-mode ABI definition, not a live kernel round trip.

## Explicit non-goals

This driver does not implement Xbox system calls, Xbox kernel exports, XBE
execution, CPU translation, graphics, audio, storage, or networking. The next
stage is to identify a concrete runtime requirement before adding any further
kernel-mode operation.
