#pragma once

/*
 * WSX 1 kernel/user protocol.
 * Include <ntddk.h> before this header in kernel code, or <Windows.h>
 * before it in user-mode code so CTL_CODE and access constants are defined.
 */

#define WSX1_DEVICE_TYPE 0x8000
#define IOCTL_WSX1_QUERY_VERSION \
    CTL_CODE(WSX1_DEVICE_TYPE, 0x800, METHOD_BUFFERED, FILE_READ_DATA)

#define WSX1_PROTOCOL_MAJOR 1u
#define WSX1_PROTOCOL_MINOR 0u

#define WSX1_CAPABILITY_VERSION_QUERY 0x00000001u

typedef struct _WSX1_QUERY_VERSION_OUTPUT {
    unsigned long Size;
    unsigned long ProtocolMajor;
    unsigned long ProtocolMinor;
    unsigned long Capabilities;
} WSX1_QUERY_VERSION_OUTPUT, *PWSX1_QUERY_VERSION_OUTPUT;
