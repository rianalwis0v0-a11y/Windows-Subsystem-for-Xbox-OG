#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <winioctl.h>

#include "driver_client.hpp"
#include "wsx1_driver_protocol.h"

namespace wsx::driver {

DriverClient::~DriverClient() {
    disconnect();
}

bool DriverClient::connect() {
    disconnect();
    lastError_ = ERROR_SUCCESS;

    HANDLE device = CreateFileW(
        L"\\\\.\\WSX1",
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr
    );

    if (device == INVALID_HANDLE_VALUE) {
        lastError_ = GetLastError();
        return false;
    }

    handle_ = device;
    return true;
}

void DriverClient::disconnect() noexcept {
    if (handle_ != nullptr) {
        CloseHandle(static_cast<HANDLE>(handle_));
        handle_ = nullptr;
    }
}

bool DriverClient::connected() const noexcept {
    return handle_ != nullptr;
}

bool DriverClient::queryVersion(DriverVersion& version) {
    version = {};

    if (!connected()) {
        lastError_ = ERROR_INVALID_HANDLE;
        return false;
    }

    WSX1_QUERY_VERSION_OUTPUT output{};
    DWORD bytesReturned = 0;
    const BOOL ok = DeviceIoControl(
        static_cast<HANDLE>(handle_), IOCTL_WSX1_QUERY_VERSION,
        nullptr, 0, &output, static_cast<DWORD>(sizeof(output)),
        &bytesReturned, nullptr);

    if (!ok) {
        lastError_ = GetLastError();
        return false;
    }

    if (bytesReturned != static_cast<DWORD>(sizeof(output)) ||
        output.Size != static_cast<ULONG>(sizeof(output)) ||
        output.ProtocolMajor != WSX1_PROTOCOL_MAJOR ||
        output.ProtocolMinor < 1u ||
        (output.Capabilities & WSX1_CAPABILITY_VERSION_QUERY) == 0) {
        lastError_ = ERROR_REVISION_MISMATCH;
        return false;
    }

    version.major = output.ProtocolMajor;
    version.minor = output.ProtocolMinor;
    version.capabilities = output.Capabilities;
    lastError_ = ERROR_SUCCESS;
    return true;
}

bool DriverClient::ping(std::uint64_t nonce) {
    if (!connected()) {
        lastError_ = ERROR_INVALID_HANDLE;
        return false;
    }

    WSX1_PING_INPUT input{};
    input.Size = static_cast<ULONG>(sizeof(input));
    input.Nonce = nonce;

    WSX1_PING_OUTPUT output{};
    DWORD bytesReturned = 0;
    const BOOL ok = DeviceIoControl(
        static_cast<HANDLE>(handle_), IOCTL_WSX1_PING,
        &input, static_cast<DWORD>(sizeof(input)),
        &output, static_cast<DWORD>(sizeof(output)),
        &bytesReturned, nullptr);

    if (!ok) {
        lastError_ = GetLastError();
        return false;
    }

    if (bytesReturned != static_cast<DWORD>(sizeof(output)) ||
        output.Size != static_cast<ULONG>(sizeof(output)) ||
        output.Status != WSX1_PING_STATUS_OK ||
        output.Nonce != nonce) {
        lastError_ = ERROR_INVALID_DATA;
        return false;
    }

    lastError_ = ERROR_SUCCESS;
    return true;
}

unsigned long DriverClient::lastError() const noexcept {
    return lastError_;
}

} // namespace wsx::driver

#endif // _WIN32
