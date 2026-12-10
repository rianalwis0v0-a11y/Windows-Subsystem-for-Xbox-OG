cmake_minimum_required(VERSION 3.20)
project(WSX2 VERSION 0.4.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_library(wsx2_core
    common/runtime/container_manager.cpp
    common/runtime/logger.cpp
    common/api/wsx.cpp
    wsx2/guest/utility_vm.cpp
)

if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8)
    target_sources(wsx2_core PRIVATE wsx2/hypervisor/whp_backend.cpp)
    target_link_libraries(wsx2_core PRIVATE WinHvPlatform)
else()
    target_sources(wsx2_core PRIVATE wsx2/hypervisor/whp_backend_stub.cpp)
endif()

target_include_directories(wsx2_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/common/runtime
    ${CMAKE_CURRENT_SOURCE_DIR}/common/api
    ${CMAKE_CURRENT_SOURCE_DIR}/wsx2/hypervisor
    ${CMAKE_CURRENT_SOURCE_DIR}/wsx2/guest
)

add_executable(wsx2ctl tools/wsxctl.cpp)
target_link_libraries(wsx2ctl PRIVATE wsx2_core)

add_executable(wsx2_lifecycle_test tests/lifecycle_test.cpp)
target_link_libraries(wsx2_lifecycle_test PRIVATE wsx2_core)
add_test(NAME wsx2_lifecycle_test COMMAND wsx2_lifecycle_test)

add_executable(wsx2_c_api_test tests/c_api_test.c)
target_link_libraries(wsx2_c_api_test PRIVATE wsx2_core)
set_target_properties(wsx2_c_api_test PROPERTIES LINKER_LANGUAGE CXX)
add_test(NAME wsx2_c_api_test COMMAND wsx2_c_api_test)

add_executable(wsx2_whp_backend_test wsx2/tests/whp_backend_test.cpp)
target_link_libraries(wsx2_whp_backend_test PRIVATE wsx2_core)
add_test(NAME wsx2_whp_backend_test COMMAND wsx2_whp_backend_test)

add_executable(wsx2_utility_vm_config_test wsx2/tests/utility_vm_config_test.cpp)
target_link_libraries(wsx2_utility_vm_config_test PRIVATE wsx2_core)
add_test(NAME wsx2_utility_vm_config_test COMMAND wsx2_utility_vm_config_test)
