#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace wsx::blueprint {
enum class Backend { WindowsHypervisorPlatform };
enum class DeviceKind { XboxChipset, Nv2aGpu, McpxAudio, IdeStorage, Ethernet };
struct Device { DeviceKind kind; bool enabled{true}; };
struct VmBlueprint { std::uint32_t version{1}; std::string name; Backend backend{Backend::WindowsHypervisorPlatform}; std::uint32_t memory_mb{256}, virtual_processors{1}; std::string guest_kernel; std::vector<Device> devices; };
struct Validation { bool valid; std::string reason; };
Validation validate(const VmBlueprint&); const char* device_name(DeviceKind) noexcept;
}