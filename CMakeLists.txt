cmake_minimum_required(VERSION 3.20)
project(WSX1 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_library(wsx1_core
    common/runtime/container_manager.cpp
    common/runtime/logger.cpp
    common/api/wsx.cpp
)
target_include_directories(wsx1_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/common/runtime
    ${CMAKE_CURRENT_SOURCE_DIR}/common/api
)

add_executable(wsx1ctl tools/wsxctl.cpp)
target_link_libraries(wsx1ctl PRIVATE wsx1_core)

add_executable(wsx1_lifecycle_test tests/lifecycle_test.cpp)
target_link_libraries(wsx1_lifecycle_test PRIVATE wsx1_core)
add_test(NAME wsx1_lifecycle_test COMMAND wsx1_lifecycle_test)

add_executable(wsx1_c_api_test tests/c_api_test.c)
target_link_libraries(wsx1_c_api_test PRIVATE wsx1_core)
set_target_properties(wsx1_c_api_test PROPERTIES LINKER_LANGUAGE CXX)
add_test(NAME wsx1_c_api_test COMMAND wsx1_c_api_test)
