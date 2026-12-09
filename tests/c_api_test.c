#include "../common/api/wsx.h"

int main(void) {
    WSX_MANAGER* manager = wsx_manager_create();
    WSX_CONTAINER_ID id = 0;
    WSX_CONTAINER_STATE state = WSX_STATE_CREATED;
    if (!manager) return 1;
    if (wsx_container_create(manager, &id) != WSX_STATUS_OK) return 2;
    if (wsx_container_stage_kernel(manager, id, "c-api-placeholder.xkr") != WSX_STATUS_OK) return 3;
    if (wsx_container_start(manager, id) != WSX_STATUS_OK) return 4;
    if (wsx_container_get_state(manager, id, &state) != WSX_STATUS_OK) return 5;
    if (state != WSX_STATE_RUNNING) return 6;
    if (wsx_container_stop(manager, id) != WSX_STATUS_OK) return 7;
    if (wsx_container_destroy(manager, id) != WSX_STATUS_OK) return 8;
    wsx_manager_destroy(manager);
    return 0;
}
