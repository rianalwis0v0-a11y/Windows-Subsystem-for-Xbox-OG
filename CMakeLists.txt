cmake_minimum_required(VERSION 3.20)
project(WSX VERSION 0.4.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_library(wsx_core
    common/runtime/container_manager.cpp
    common/runtime/logger.cpp
    common/api/wsx.cpp
    common/guest/utility_vm.cpp
)

if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8)
    target_sources(wsx_core PRIVATE common/hypervisor/whp_backend.cpp)
    target_link_libraries(wsx_core PRIVATE WinHvPlatform)
else()
    target_sources(wsx_core PRIVATE common/hypervisor/whp_backend_stub.cpp)
endif()

target_include_directories(wsx_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/common/runtime
    ${CMAKE_CURRENT_SOURCE_DIR}/common/api
    ${CMAKE_CURRENT_SOURCE_DIR}/common/hypervisor
    ${CMAKE_CURRENT_SOURCE_DIR}/common/guest
)

add_executable(wsxctl tools/wsxctl.cpp)
target_link_libraries(wsxctl PRIVATE wsx_core)

add_executable(wsx_lifecycle_test tests/lifecycle_test.cpp)
target_link_libraries(wsx_lifecycle_test PRIVATE wsx_core)
add_test(NAME wsx_lifecycle_test COMMAND wsx_lifecycle_test)

add_executable(wsx_c_api_test tests/c_api_test.c)
target_link_libraries(wsx_c_api_test PRIVATE wsx_core)
set_target_properties(wsx_c_api_test PROPERTIES LINKER_LANGUAGE CXX)
add_test(NAME wsx_c_api_test COMMAND wsx_c_api_test)

add_executable(wsx_whp_backend_test tests/whp_backend_test.cpp)
target_link_libraries(wsx_whp_backend_test PRIVATE wsx_core)
add_test(NAME wsx_whp_backend_test COMMAND wsx_whp_backend_test)

add_executable(wsx_utility_vm_config_test tests/utility_vm_config_test.cpp)
target_link_libraries(wsx_utility_vm_config_test PRIVATE wsx_core)
add_test(NAME wsx_utility_vm_config_test COMMAND wsx_utility_vm_config_test)
