#include "../common/api/wsx.h"
#include "../common/runtime/logger.hpp"

#include <iostream>
#include <string_view>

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
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "demo")
        return lifecycle_demo();

    std::cout << "WSX 1 lightweight compatibility runtime\n"
              << "Usage: wsx1ctl demo\n"
              << "No VM or Xbox application execution is implemented yet.\n";
    return argc == 1 ? 0 : 2;
}
