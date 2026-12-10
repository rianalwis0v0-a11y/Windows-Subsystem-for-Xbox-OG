#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <winioctl.h>

#include "../driver/wsx1_driver_protocol.h"

#include <cstddef>
#include <iostream>

static_assert(sizeof(WSX1_QUERY_VERSION_OUTPUT) == 16);
static_assert(offsetof(WSX1_QUERY_VERSION_OUTPUT, Capabilities) == 12);
static_assert(sizeof(WSX1_PING_INPUT) == 16);
static_assert(offsetof(WSX1_PING_INPUT, Nonce) == 8);
static_assert(sizeof(WSX1_PING_OUTPUT) == 16);
static_assert(offsetof(WSX1_PING_OUTPUT, Nonce) == 8);
static_assert(WSX1_DEVICE_TYPE == 0x8000u);
static_assert(WSX1_PROTOCOL_MAJOR == 1u);
static_assert(WSX1_PROTOCOL_MINOR == 2u);
static_assert(IOCTL_WSX1_QUERY_VERSION ==
    CTL_CODE(0x8000u, 0x800u, METHOD_BUFFERED, FILE_READ_DATA));
static_assert(IOCTL_WSX1_PING ==
    CTL_CODE(0x8000u, 0x801u, METHOD_BUFFERED, FILE_READ_DATA));

int main() {
    std::cout << "WSX1 protocol v1.2 layout and IOCTL definitions: OK\n";
    return 0;
}

#else
int main() { return 0; }
#endif
