#pragma once

#include <stdint.h>

#if defined(_WIN32) && defined(WSX_BUILD_SHARED)
  #if defined(WSX_EXPORTS)
    #define WSX_API __declspec(dllexport)
  #else
    #define WSX_API __declspec(dllimport)
  #endif
#else
  #define WSX_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct WSX_MANAGER WSX_MANAGER;
typedef uint64_t WSX_CONTAINER_ID;

typedef enum WSX_STATUS {
    WSX_STATUS_OK = 0,
    WSX_STATUS_INVALID_ARGUMENT = 1,
    WSX_STATUS_NOT_FOUND = 2,
    WSX_STATUS_INVALID_STATE = 3,
    WSX_STATUS_INTERNAL_ERROR = 4
} WSX_STATUS;

typedef enum WSX_CONTAINER_STATE {
    WSX_STATE_CREATED = 0,
    WSX_STATE_KERNEL_STAGED = 1,
    WSX_STATE_RUNNING = 2,
    WSX_STATE_STOPPED = 3
} WSX_CONTAINER_STATE;

/* These functions manage logical state only. They do not execute guest code. */
WSX_API WSX_MANAGER* wsx_manager_create(void);
WSX_API void wsx_manager_destroy(WSX_MANAGER* manager);
WSX_API WSX_STATUS wsx_container_create(WSX_MANAGER* manager, WSX_CONTAINER_ID* out_id);
WSX_API WSX_STATUS wsx_container_stage_kernel(WSX_MANAGER* manager, WSX_CONTAINER_ID id, const char* path);
WSX_API WSX_STATUS wsx_container_start(WSX_MANAGER* manager, WSX_CONTAINER_ID id);
WSX_API WSX_STATUS wsx_container_stop(WSX_MANAGER* manager, WSX_CONTAINER_ID id);
WSX_API WSX_STATUS wsx_container_destroy(WSX_MANAGER* manager, WSX_CONTAINER_ID id);
WSX_API WSX_STATUS wsx_container_get_state(WSX_MANAGER* manager, WSX_CONTAINER_ID id, WSX_CONTAINER_STATE* out_state);

#ifdef __cplusplus
}
#endif
