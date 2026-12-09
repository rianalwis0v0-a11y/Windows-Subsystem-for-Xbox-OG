#include "../common/api/wsx.h"
#include "../common/runtime/logger.hpp"

#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    if (argc != 2 || std::string_view(argv[1]) != "demo") {
        std::cout << "WSX host runtime 0.2.0\n"
                  << "Usage: wsxctl demo\n"
                  << "The demo exercises logical lifecycle state only.\n";
        return argc == 1 ? 0 : 2;
    }

    WSX_MANAGER* manager = wsx_manager_create();
    if (!manager) {
        wsx::log(wsx::LogLevel::Error, "wsxctl", "manager allocation failed");
        return 1;
    }

    WSX_CONTAINER_ID id{};
    WSX_STATUS status = wsx_container_create(manager, &id);
    if (status == WSX_STATUS_OK) status = wsx_container_stage_kernel(manager, id, "placeholder-only.xkr");
    if (status == WSX_STATUS_OK) status = wsx_container_start(manager, id);

    WSX_CONTAINER_STATE state{};
    if (status == WSX_STATUS_OK) status = wsx_container_get_state(manager, id, &state);

    if (status == WSX_STATUS_OK) {
        wsx::log(wsx::LogLevel::Info, "wsxctl", "container lifecycle demo completed; no guest code executed");
        std::cout << "Container " << id << " reached state " << static_cast<int>(state) << ".\n";
        (void)wsx_container_stop(manager, id);
        (void)wsx_container_destroy(manager, id);
    } else {
        wsx::log(wsx::LogLevel::Error, "wsxctl", "container lifecycle demo failed");
    }

    wsx_manager_destroy(manager);
    return status == WSX_STATUS_OK ? 0 : 1;
}
