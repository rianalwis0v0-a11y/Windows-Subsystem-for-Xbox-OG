cmake_minimum_required(VERSION 3.20)
project(WSX VERSION 0.2.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_library(wsx_core
    common/runtime/container_manager.cpp
    common/runtime/logger.cpp
    common/api/wsx.cpp
)
target_include_directories(wsx_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/common/runtime
    ${CMAKE_CURRENT_SOURCE_DIR}/common/api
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
