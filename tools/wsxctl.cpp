#include "../common/api/wsx.h"
#include "../common/runtime/logger.hpp"

#include <iostream>
#include <string_view>

#ifdef _WIN32
#include "../wsx1/driver/driver_client.hpp"
#endif

namespace {
int lifecycle_demo() {
    WSX_MANAGER* manager = wsx_manager_create();
    if (!manager) {
        wsx::log(wsx::LogLevel::Error, "wsx1ctl", "manager allocation failed");
        return 1;
    }

    WSX_CONTAINER_ID id{};
    WSX_STATUS status = wsx_container_create(manager, &id);
    if (status == WSX_STATUS_OK)
        status = wsx_container_stage_kernel(manager, id, "placeholder-only.xbe");
    if (status == WSX_STATUS_OK)
        status = wsx_container_start(manager, id);

    WSX_CONTAINER_STATE state{};
    if (status == WSX_STATUS_OK)
        status = wsx_container_get_state(manager, id, &state);

    if (status == WSX_STATUS_OK) {
        std::cout << "WSX 1 lifecycle demo reached state "
                  << static_cast<int>(state)
                  << ". No XBE was loaded or executed.\n";
        (void)wsx_container_stop(manager, id);
        (void)wsx_container_destroy(manager, id);
    } else {
        wsx::log(wsx::LogLevel::Error, "wsx1ctl", "lifecycle demo failed");
    }

    wsx_manager_destroy(manager);
    return status == WSX_STATUS_OK ? 0 : 1;
}

#ifdef _WIN32
int driver_status() {
    wsx::driver::DriverClient client;
    if (!client.connect()) {
        std::cerr << "Cannot open \\\\.\\WSX1 (Win32 error "
                  << client.lastError()
                  << "). Is the WSX1 driver installed, running, and accessible?\n";
        return 1;
    }

    wsx::driver::DriverVersion version{};
    if (!client.queryVersion(version)) {
        std::cerr << "WSX1 driver version query failed (Win32 error "
                  << client.lastError() << ").\n";
        return 1;
    }

    std::cout << "WSX1 driver connected\n"
              << "Protocol: " << version.major << "." << version.minor << "\n"
              << "Capabilities: 0x" << std::hex << version.capabilities << std::dec << "\n";

    if ((version.capabilities & 0x00000002u) != 0) {
        constexpr std::uint64_t probeNonce = 0x5753583150494E47ull;
        if (!client.ping(probeNonce)) {
            std::cerr << "WSX1 ping failed (Win32 error " << client.lastError() << ").\n";
            return 1;
        }
        std::cout << "Buffered IOCTL ping: OK\n";
    }
    return 0;
}
#endif
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "demo")
        return lifecycle_demo();

#ifdef _WIN32
    if (argc == 2 && std::string_view(argv[1]) == "driver-status")
        return driver_status();
#endif

    std::cout << "WSX 1 lightweight compatibility runtime\n"
              << "Usage: wsx1ctl demo";
#ifdef _WIN32
    std::cout << " | wsx1ctl driver-status";
#endif
    std::cout << "\nNo Xbox application execution is implemented yet.\n";
    return argc == 1 ? 0 : 2;
}
