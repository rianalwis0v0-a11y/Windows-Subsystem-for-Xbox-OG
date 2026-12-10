#pragma once

#include <cstdint>
#include <string>

namespace wsx::host {

// WSX-owned backend boundary, following the backend-independent design pattern
// used by Microsoft's public WSL source. This is not copied WSL implementation.
enum class BackendKind { WindowsHypervisorPlatform };
enum class BackendState { Created, Running, Stopped, Failed };

struct VmResources {
    std::uint32_t memory_mb{};
    std::uint32_t virtual_processors{};
};

struct BackendResult {
    bool success{};
    long native_code{};
    std::string stage;
};

class IVirtualMachineBackend {
public:
    virtual ~IVirtualMachineBackend() = default;
    virtual BackendKind kind() const noexcept = 0;
    virtual BackendState state() const noexcept = 0;
    virtual BackendResult create(const VmResources&) = 0;
    virtual BackendResult load_guest_image(const std::string& image_path) = 0;
    virtual BackendResult start() = 0;
    virtual BackendResult stop() noexcept = 0;
};

} // namespace wsx::host
