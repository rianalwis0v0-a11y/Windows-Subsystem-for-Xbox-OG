#include "utility_vm.hpp"

namespace wsx::guest {

ConfigResult validate(const UtilityVmConfig& config) {
    if (config.name.empty()) {
        return {false, "VM name must not be empty"};
    }
    if (config.name.size() > 48) {
        return {false, "VM name must be 48 characters or fewer"};
    }
    for (const unsigned char ch : config.name) {
        const bool allowed =
            (ch >= 'a' && ch <= 'z') ||
            (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') ||
            ch == '-' || ch == '_';
        if (!allowed) {
            return {false, "VM name may contain only letters, digits, '-' and '_'"};
        }
    }
    if (config.memory_mb < 64 || config.memory_mb > 1024) {
        return {false, "memory must be between 64 MiB and 1024 MiB"};
    }
    if (config.virtual_processors < 1 || config.virtual_processors > 2) {
        return {false, "virtual processor count must be 1 or 2"};
    }
    return {true, "configuration valid"};
}

const char* backend_name(HypervisorBackend backend) noexcept {
    switch (backend) {
    case HypervisorBackend::WindowsHypervisorPlatform:
        return "WHP";
    }
    return "unknown";
}

const char* state_name(VmState state) noexcept {
    switch (state) {
    case VmState::Defined: return "defined";
    case VmState::Starting: return "starting";
    case VmState::Running: return "running";
    case VmState::Stopping: return "stopping";
    case VmState::Stopped: return "stopped";
    case VmState::Failed: return "failed";
    }
    return "unknown";
}

} // namespace wsx::guest
