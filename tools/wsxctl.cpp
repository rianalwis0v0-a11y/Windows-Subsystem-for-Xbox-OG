#include "../common/api/wsx.h"
#include "../common/runtime/logger.hpp"
#include "../wsx2/hypervisor/whp_backend.hpp"

#include <iostream>
#include <string_view>

namespace {
int lifecycle_demo() {
    WSX_MANAGER* manager = wsx_manager_create();
    if (!manager) {
        wsx::log(wsx::LogLevel::Error, "wsx2ctl", "manager allocation failed");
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
        std::cout << "WSX 2 host lifecycle demo reached state "
                  << static_cast<int>(state)
                  << ". No guest kernel or XBE was loaded or executed.\n";
        (void)wsx_container_stop(manager, id);
        (void)wsx_container_destroy(manager, id);
    } else {
        wsx::log(wsx::LogLevel::Error, "wsx2ctl", "lifecycle demo failed");
    }

    wsx_manager_destroy(manager);
    return status == WSX_STATUS_OK ? 0 : 1;
}

int whp_info() {
    const auto result = wsx::whp::probe();
    std::cout << "WHP: " << wsx::whp::availability_name(result.availability)
              << " (native_code=" << result.native_code << ")\n";
    return result.availability == wsx::whp::Availability::Available ? 0 : 3;
}

int whp_smoke() {
    const auto result = wsx::whp::run_partition_smoke_test();
    if (result.success) {
        std::cout << "WHP partition smoke test passed: " << result.stage
                  << ". No guest instructions were executed.\n";
        return 0;
    }
    std::cerr << "WHP partition smoke test failed at " << result.stage
              << " (native_code=" << result.native_code << ")\n";
    return 3;
}
}

int main(int argc, char** argv) {
    if (argc == 2) {
        const std::string_view command(argv[1]);
        if (command == "demo") return lifecycle_demo();
        if (command == "whp-info") return whp_info();
        if (command == "whp-smoke") return whp_smoke();
    }

    std::cout << "WSX 2 virtualized Xbox environment\n"
              << "Usage: wsx2ctl <demo|whp-info|whp-smoke>\n"
              << "The current WHP smoke test creates a partition and vCPU but "
                 "does not execute guest code.\n";
    return argc == 1 ? 0 : 2;
}
