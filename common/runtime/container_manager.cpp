#include "container_manager.hpp"

namespace wsx {

Status ContainerManager::create(ContainerId& out_id) {
    const auto id = next_id_++;
    containers_.emplace(id, ContainerInfo{id, ContainerState::Created, {}});
    out_id = id;
    return Status::Ok;
}

Status ContainerManager::load_kernel(ContainerId id, const std::string& path) {
    const auto it = containers_.find(id);
    if (it == containers_.end()) return Status::NotFound;
    if (path.empty()) return Status::InvalidArgument;
    if (it->second.state != ContainerState::Created &&
        it->second.state != ContainerState::Stopped) return Status::InvalidState;
    it->second.kernel_path = path; // Records a path; no binary is opened or executed.
    it->second.state = ContainerState::KernelStaged;
    return Status::Ok;
}

Status ContainerManager::start(ContainerId id) {
    const auto it = containers_.find(id);
    if (it == containers_.end()) return Status::NotFound;
    if (it->second.state != ContainerState::KernelStaged &&
        it->second.state != ContainerState::Stopped) return Status::InvalidState;
    if (it->second.kernel_path.empty()) return Status::InvalidState;
    // Logical state transition only. A real execution backend is not implemented.
    it->second.state = ContainerState::Running;
    return Status::Ok;
}

Status ContainerManager::stop(ContainerId id) {
    const auto it = containers_.find(id);
    if (it == containers_.end()) return Status::NotFound;
    if (it->second.state != ContainerState::Running) return Status::InvalidState;
    it->second.state = ContainerState::Stopped;
    return Status::Ok;
}

Status ContainerManager::destroy(ContainerId id) {
    const auto it = containers_.find(id);
    if (it == containers_.end()) return Status::NotFound;
    if (it->second.state == ContainerState::Running) return Status::InvalidState;
    containers_.erase(it);
    return Status::Ok;
}

Status ContainerManager::inspect(ContainerId id, ContainerInfo& out_info) const {
    const auto it = containers_.find(id);
    if (it == containers_.end()) return Status::NotFound;
    out_info = it->second;
    return Status::Ok;
}

} // namespace wsx
