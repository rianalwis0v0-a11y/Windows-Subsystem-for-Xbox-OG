#include "container_manager.hpp"

#include <iostream>

#define CHECK(expression) do { \
    if (!(expression)) { \
        std::cerr << "FAILED: " #expression << " at line " << __LINE__ << '\\n'; \
        return 1; \
    } \
} while (false)

int main() {
    wsx::ContainerManager manager;
    wsx::ContainerId id{};
    wsx::ContainerInfo info{};

    CHECK(manager.create(id) == wsx::Status::Ok);
    CHECK(manager.inspect(id, info) == wsx::Status::Ok);
    CHECK(info.state == wsx::ContainerState::Created);

    CHECK(manager.load_kernel(id, "test-only-placeholder.xkr") == wsx::Status::Ok);
    CHECK(manager.start(id) == wsx::Status::Ok);
    CHECK(manager.start(id) == wsx::Status::InvalidState);
    CHECK(manager.stop(id) == wsx::Status::Ok);
    CHECK(manager.destroy(id) == wsx::Status::Ok);
    CHECK(manager.inspect(id, info) == wsx::Status::NotFound);

    std::cout << "WSX lifecycle state test passed. No guest code was executed.\\n";
    return 0;
}
