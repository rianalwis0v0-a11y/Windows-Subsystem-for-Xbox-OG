#pragma once

#include <cstdint>
#include <string>

#ifdef _WIN32
namespace wsx::driver {

struct DriverVersion {
    std::uint32_t major{};
    std::uint32_t minor{};
    std::uint32_t capabilities{};
};

/*
 * User-mode client for the WSX1 WDM control device.
 * This client only queries the protocol version; it does not load or install
 * the driver and does not expose privileged operations.
 */
class DriverClient {
public:
    DriverClient() = default;
    ~DriverClient();

    DriverClient(const DriverClient&) = delete;
    DriverClient& operator=(const DriverClient&) = delete;

    bool connect();
    void disconnect() noexcept;
    bool connected() const noexcept;
    bool queryVersion(DriverVersion& version);

    // Last Win32 error from CreateFileW or DeviceIoControl; zero on success.
    unsigned long lastError() const noexcept;

private:
    void* handle_{};
    unsigned long lastError_{};
};

} // namespace wsx::driver
#endif
