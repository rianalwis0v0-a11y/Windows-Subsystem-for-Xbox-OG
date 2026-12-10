#pragma once

#include <cstdint>

#ifdef _WIN32
namespace wsx::driver {

struct DriverVersion {
    std::uint32_t major{};
    std::uint32_t minor{};
    std::uint32_t capabilities{};
};

/*
 * User-mode client for the WSX1 WDM control device.
 * It never installs the driver and exposes only bounded protocol operations.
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
    bool ping(std::uint64_t nonce);

    // Last Win32 error from CreateFileW or DeviceIoControl; zero on success.
    unsigned long lastError() const noexcept;

private:
    void* handle_{};
    unsigned long lastError_{};
};

} // namespace wsx::driver
#endif
