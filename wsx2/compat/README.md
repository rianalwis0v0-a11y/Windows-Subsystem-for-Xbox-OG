# WSX2 compatibility subsystem

This directory mirrors the tested WSX1 guest API dispatcher. Keep its guest
ABI, registry behavior, and dispatch status semantics synchronized with
`wsx1/compat/`.

`GuestApiRegistry` maps Xbox library/ordinal pairs to WSX-owned host handlers.
`GuestCallFrame` carries decoded arguments and result/status slots. Dispatch
validates the call frame and returns explicit statuses; unknown exports remain
unsupported rather than pretending to succeed.

WSX2 can supply a VM-like CPU execution backend and Xbox device compatibility
underneath this layer, but Xbox API behavior belongs to this shared
compatibility subsystem. Do not implement a second, divergent Xbox export
registry in the WSX2 hypervisor code.

This is still an early dispatch foundation, not a complete Xbox API
implementation, XBE loader, OXOS loader, or CPU executor. Real handlers must
be added only after their ABI and observable behavior are documented and tested.
