# WSX 1: WSL 1 architecture research

WSL 1 translates Linux system calls into Windows operations without booting a
Linux utility VM. Its proprietary kernel-mode compatibility driver (commonly
called LxCore) is not included in Microsoft's public WSL source repository.
WSX cannot be produced by copying the complete WSL 1 implementation.

## WSX 1 design
- Native Windows-hosted runtime; no VM, WHP partition, guest kernel or virtual chipset.
- Independently implemented XBE loader and guest API dispatcher.
- Xbox library/ordinal imports resolve to WSX-owned handlers.
- Host services provide graphics, audio, storage, input and networking.
- A small WSX-owned WDM driver provides only narrowly scoped privileged support.
- Unsupported exports report explicit unsupported status; no fake success handlers.

The initial `GuestApiRegistry` is dispatch metadata scaffolding only. The initial
kernel driver is a separate WDM control-device prototype: it exposes a secured
version-query IOCTL and no Xbox compatibility operations yet. Neither component
loads XBE files or implements Xbox system calls.

Public WSL concepts used as references: guest/host ABI separation, syscall/API
translation, and separation of lifecycle, compatibility dispatch and host
services. This is an independent WSX design, not a port of Microsoft's
unpublished LxCore driver. Do not use leaked or unauthorized Xbox source.
