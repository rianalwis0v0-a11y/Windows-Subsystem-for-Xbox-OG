#include "../common/api/wsx.h"
#include "../common/guest/utility_vm.hpp"
#include "../common/hypervisor/whp_backend.hpp"
#include "../common/runtime/logger.hpp"

#include <iostream>
#include <string>
#include <string_view>

namespace {

int whp_info() {
    const auto result = wsx::whp::probe();
    std::cout << "WHP: " << wsx::whp::availability_name(result.availability);
    if (result.native_code != 0) {
        std::cout << " (HRESULT 0x" << std::hex
                  << static_cast<unsigned long>(result.native_code) << std::dec << ")";
    }
    std::cout << '\n';
    return result.availability == wsx::whp::Availability::Available ? 0 : 1;
}

int whp_smoke() {
    const auto result = wsx::whp::run_partition_smoke_test();
    if (!result.success) {
        std::cerr << "WHP smoke test failed at: " << result.stage;
        if (result.native_code != 0) {
            std::cerr << " (HRESULT 0x" << std::hex
                      << static_cast<unsigned long>(result.native_code) << std::dec << ")";
        }
        std::cerr << '\n';
        return 1;
    }
    std::cout << "WHP partition smoke test passed: one vCPU created, one 4 KiB "
                 "GPA page mapped, and all resources released. No guest code executed.\n";
    return 0;
}

int vm_plan(std::string_view name) {
    wsx::guest::UtilityVmConfig config{std::string(name), 256, 1};
    const auto result = wsx::guest::validate(config);
    if (!result.valid) {
        std::cerr << "Invalid WSX VM configuration: " << result.reason << '\n';
        return 2;
    }
    std::cout << "WSX utility VM configuration\n"
              << "  name: " << config.name << '\n'
              << "  backend: " << wsx::guest::backend_name(config.backend) << '\n'
              << "  memory: " << config.memory_mb << " MiB\n'
              << "  vCPUs: " << config.virtual_processors << '\n'
              << "  state: " << wsx::guest::state_name(wsx::guest::VmState::Defined) << '\n'
              << "This is a validated plan only; no VM or guest has been started.\n";
    return 0;
}

int lifecycle_demo() {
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

} // namespace

int main(int argc, char** argv) {
    if (argc == 2) {
        const std::string_view command(argv[1]);
        if (command == "demo") return lifecycle_demo();
        if (command == "whp-info") return whp_info();
        if (command == "whp-smoke") return whp_smoke();
    }
    if (argc == 3 && std::string_view(argv[1]) == "vm-plan") {
        return vm_plan(argv[2]);
    }
    std::cout << "WSX host runtime 0.4.0 preview\n"
              << "Usage: wsxctl demo | whp-info | whp-smoke | vm-plan <name>\n"
              << "demo: logical lifecycle only\n"
              << "whp-info: detect Windows Hypervisor Platform\n"
              << "whp-smoke: create a partition, map one page, create a vCPU, tear down\n"
              << "vm-plan: validate and display a utility VM configuration only\n"
              << "No command currently boots an Xbox guest.\n";
    return argc == 1 ? 0 : 2;
}
