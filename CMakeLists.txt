cmake_minimum_required(VERSION 3.20)
project(WSX VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_library(wsx_core
    common/runtime/container_manager.cpp
)
target_include_directories(wsx_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/common/runtime)

add_executable(wsx_lifecycle_test tests/lifecycle_test.cpp)
target_link_libraries(wsx_lifecycle_test PRIVATE wsx_core)
add_test(NAME wsx_lifecycle_test COMMAND wsx_lifecycle_test)
