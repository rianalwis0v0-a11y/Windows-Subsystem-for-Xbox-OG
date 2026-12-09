#include "wsx.h"
#include "../runtime/container_manager.hpp"

#include <new>
#include <string>

struct WSX_MANAGER {
    wsx::ContainerManager implementation;
};

namespace {
WSX_STATUS convert_status(wsx::Status status) {
    switch (status) {
    case wsx::Status::Ok: return WSX_STATUS_OK;
    case wsx::Status::InvalidArgument: return WSX_STATUS_INVALID_ARGUMENT;
    case wsx::Status::NotFound: return WSX_STATUS_NOT_FOUND;
    case wsx::Status::InvalidState: return WSX_STATUS_INVALID_STATE;
    }
    return WSX_STATUS_INTERNAL_ERROR;
}
}

extern "C" {

WSX_MANAGER* wsx_manager_create(void) {
    return new (std::nothrow) WSX_MANAGER{};
}

void wsx_manager_destroy(WSX_MANAGER* manager) {
    delete manager;
}

WSX_STATUS wsx_container_create(WSX_MANAGER* manager, WSX_CONTAINER_ID* out_id) {
    if (!manager || !out_id) return WSX_STATUS_INVALID_ARGUMENT;
    return convert_status(manager->implementation.create(*out_id));
}

WSX_STATUS wsx_container_stage_kernel(WSX_MANAGER* manager, WSX_CONTAINER_ID id, const char* path) {
    if (!manager || !path) return WSX_STATUS_INVALID_ARGUMENT;
    return convert_status(manager->implementation.load_kernel(id, std::string(path)));
}

WSX_STATUS wsx_container_start(WSX_MANAGER* manager, WSX_CONTAINER_ID id) {
    if (!manager) return WSX_STATUS_INVALID_ARGUMENT;
    return convert_status(manager->implementation.start(id));
}

WSX_STATUS wsx_container_stop(WSX_MANAGER* manager, WSX_CONTAINER_ID id) {
    if (!manager) return WSX_STATUS_INVALID_ARGUMENT;
    return convert_status(manager->implementation.stop(id));
}

WSX_STATUS wsx_container_destroy(WSX_MANAGER* manager, WSX_CONTAINER_ID id) {
    if (!manager) return WSX_STATUS_INVALID_ARGUMENT;
    return convert_status(manager->implementation.destroy(id));
}

WSX_STATUS wsx_container_get_state(WSX_MANAGER* manager, WSX_CONTAINER_ID id, WSX_CONTAINER_STATE* out_state) {
    if (!manager || !out_state) return WSX_STATUS_INVALID_ARGUMENT;
    wsx::ContainerInfo info{};
    const auto status = manager->implementation.inspect(id, info);
    if (status != wsx::Status::Ok) return convert_status(status);
    *out_state = static_cast<WSX_CONTAINER_STATE>(info.state);
    return WSX_STATUS_OK;
}

}
