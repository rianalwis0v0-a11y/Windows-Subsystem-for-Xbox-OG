cmake_minimum_required(VERSION 3.20)
project(WSX1 VERSION 0.4.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
enable_testing()

add_library(wsx1_core
    common/runtime/container_manager.cpp
    common/runtime/logger.cpp
    common/api/wsx.cpp
    wsx1/compat/guest_api_registry.cpp
)
if(WIN32)
    target_sources(wsx1_core PRIVATE wsx1/driver/driver_client.cpp)
    target_include_directories(wsx1_core PUBLIC wsx1/driver)
endif()
target_include_directories(wsx1_core PUBLIC common/runtime common/api wsx1/compat)

add_executable(wsx1ctl tools/wsxctl.cpp)
target_link_libraries(wsx1ctl PRIVATE wsx1_core)

add_executable(wsx1_lifecycle_test tests/lifecycle_test.cpp)
target_link_libraries(wsx1_lifecycle_test PRIVATE wsx1_core)
add_test(NAME wsx1_lifecycle_test COMMAND wsx1_lifecycle_test)

add_executable(wsx1_c_api_test tests/c_api_test.c)
target_link_libraries(wsx1_c_api_test PRIVATE wsx1_core)
set_target_properties(wsx1_c_api_test PROPERTIES LINKER_LANGUAGE CXX)
add_test(NAME wsx1_c_api_test COMMAND wsx1_c_api_test)

add_executable(wsx1_guest_api_registry_test wsx1/tests/guest_api_registry_test.cpp)
target_link_libraries(wsx1_guest_api_registry_test PRIVATE wsx1_core)
add_test(NAME wsx1_guest_api_registry_test COMMAND wsx1_guest_api_registry_test)

if(WIN32)
    add_executable(wsx1_driver_protocol_test wsx1/tests/driver_protocol_test.cpp)
    add_test(NAME wsx1_driver_protocol_test COMMAND wsx1_driver_protocol_test)
endif()
