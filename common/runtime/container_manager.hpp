#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>

namespace wsx {

using ContainerId = std::uint64_t;

enum class ContainerState {
    Created,
    KernelStaged,
    Running,
    Stopped
};

enum class Status {
    Ok,
    InvalidArgument,
    NotFound,
    InvalidState
};

struct ContainerInfo {
    ContainerId id{};
    ContainerState state{ContainerState::Created};
    std::string kernel_path;
};

// Logical lifecycle bookkeeping only; this class does not execute guest code.
class ContainerManager {
public:
    Status create(ContainerId& out_id);
    Status load_kernel(ContainerId id, const std::string& path);
    Status start(ContainerId id);
    Status stop(ContainerId id);
    Status destroy(ContainerId id);
    Status inspect(ContainerId id, ContainerInfo& out_info) const;

private:
    ContainerId next_id_{1};
    std::unordered_map<ContainerId, ContainerInfo> containers_;
};

} // namespace wsx
