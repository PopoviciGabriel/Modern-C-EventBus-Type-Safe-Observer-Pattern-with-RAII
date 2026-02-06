```cmake
cmake_minimum_required(VERSION 3.16)

project(cpp_eventbus_raii LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# EventBus library
add_library(eventbus
    src/EventBus.cpp
)

target_include_directories(eventbus PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Demo executable
add_executable(demo
    examples/main.cpp
)

target_link_libraries(demo PRIVATE eventbus)