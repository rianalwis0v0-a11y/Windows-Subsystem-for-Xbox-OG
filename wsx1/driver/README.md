# WSX 1 kernel-mode driver (initial source)

This is an independently authored Windows WDM control driver. It is **not**
Microsoft's LXCore/LxCore driver and contains no copied WSL implementation.

## Current scope

- Creates a secured control device at `\\Device\\WSX1`.
- Exposes the DOS path `\\.\\WSX1`.
- Restricts device access to LocalSystem and built-in Administrators.
- Implements one buffered IOCTL: `IOCTL_WSX1_QUERY_VERSION`.
- Rejects every other device-control request.
- Exposes no arbitrary kernel memory, physical-device, port-I/O, or kernel-call interface.

The Windows user-mode client in `driver_client.cpp` opens the device and queries
its protocol version. It does not install or start the driver.

This is a driver-loading and user/kernel protocol foundation only. It does **not**
yet implement Xbox system calls, Xbox kernel exports, XBE execution, CPU
translation, graphics, audio, storage, or networking.

## Build requirements

Build on Windows with Visual Studio and a matching Windows Driver Kit (WDK)
installed. Open `WSX1Driver.vcxproj`, select x64, and build Debug or Release.
The ordinary cross-platform CMake project intentionally does not compile this
kernel-mode target.

## Safety and installation

Do not install an experimental kernel driver on a daily-use machine. First use
a disposable Windows test VM with snapshots and kernel debugging enabled.
Windows kernel drivers require an appropriate signing/test-signing setup;
Secure Boot and platform policy may prevent test-signed drivers from loading.
Do not disable security controls on a primary PC to load this prototype.

The project currently provides source and a build project only. It does not
provide an installer, service registration script, or production signing.

## Protocol

The client opens `\\.\\WSX1` with read access and calls
`DeviceIoControl` using `IOCTL_WSX1_QUERY_VERSION`. The output is a
`WSX1_QUERY_VERSION_OUTPUT` structure. The CLI exposes this as
`wsx1ctl driver-status` on Windows.

The next stage is a narrowly scoped request protocol for concrete WSX runtime
services—not a generic syscall trampoline.
