#include "container_manager.hpp"

#include <cassert>
#include <iostream>

int main() {
    wsx::ContainerManager manager;
    wsx::ContainerId id{};
    wsx::ContainerInfo info{};

    assert(manager.create(id) == wsx::Status::Ok);
    assert(manager.inspect(id, info) == wsx::Status::Ok);
    assert(info.state == wsx::ContainerState::Created);

    assert(manager.load_kernel(id, "test-only-placeholder.xkr") == wsx::Status::Ok);
    assert(manager.start(id) == wsx::Status::Ok);
    assert(manager.start(id) == wsx::Status::InvalidState);
    assert(manager.stop(id) == wsx::Status::Ok);
    assert(manager.destroy(id) == wsx::Status::Ok);
    assert(manager.inspect(id, info) == wsx::Status::NotFound);

    std::cout << "WSX lifecycle state test passed. No guest code was executed.\n";
    return 0;
}
