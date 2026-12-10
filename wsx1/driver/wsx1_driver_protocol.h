#pragma once

/*
 * Shared WSX 1 kernel/user protocol.
 * Include <ntddk.h> in kernel code, or <Windows.h> and <winioctl.h>
 * in user-mode code before this header.
 */

#define WSX1_DEVICE_TYPE 0x8000u
#define IOCTL_WSX1_QUERY_VERSION \
    CTL_CODE(WSX1_DEVICE_TYPE, 0x800u, METHOD_BUFFERED, FILE_READ_DATA)

#define WSX1_PROTOCOL_MAJOR 1u
#define WSX1_PROTOCOL_MINOR 1u

#define WSX1_CAPABILITY_VERSION_QUERY 0x00000001u

typedef struct _WSX1_QUERY_VERSION_OUTPUT {
    ULONG Size;
    ULONG ProtocolMajor;
    ULONG ProtocolMinor;
    ULONG Capabilities;
} WSX1_QUERY_VERSION_OUTPUT, *PWSX1_QUERY_VERSION_OUTPUT;
