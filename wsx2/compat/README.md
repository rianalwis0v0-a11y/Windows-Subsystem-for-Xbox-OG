# WSX2 compatibility subsystem

This directory mirrors WSX1's typed Xbox export registry and XBE kernel-thunk
decoder. The table parser requires a zero terminator, rejects malformed entries, and bounds reads to the supplied array length. Keep the API, export metadata, validation rules, and dispatch results
synchronized with `wsx1/compat/`.

Function exports use decoded guest-call frames and validated argument counts.
Data exports resolve to guest virtual addresses and are never called as
functions. Unknown, malformed, and not-yet-implemented exports must not be
reported as successful calls.

WSX2 may use its VM-like CPU execution backend underneath this layer, but the
Xbox API contract belongs here and must not diverge from WSX1.

This is still a dispatch foundation, not a complete xboxkrnl implementation,
XBE loader, OXOS loader, or CPU executor. Function signatures and structures
must be verified against the target Xbox/XDK ABI before implementing handlers.
