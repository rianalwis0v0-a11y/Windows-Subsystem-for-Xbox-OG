#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace wsx::guest {

enum class HypervisorBackend {
    WindowsHypervisorPlatform
};

enum class VmState {
    Defined,
    Starting,
    Running,
    Stopping,
    Stopped,
    Failed
};

struct UtilityVmConfig {
    std::string name;
    std::uint32_t memory_mb{256};
    std::uint32_t virtual_processors{1};
    HypervisorBackend backend{HypervisorBackend::WindowsHypervisorPlatform};
};

struct ConfigResult {
    bool valid;
    std::string reason;
};

// WSX keeps VM policy separate from the WHP execution implementation.
// A valid configuration is not a running VM.
ConfigResult validate(const UtilityVmConfig& config);
const char* backend_name(HypervisorBackend backend) noexcept;
const char* state_name(VmState state) noexcept;

} // namespace wsx::guest
