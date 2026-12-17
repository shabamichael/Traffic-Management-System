cmake_minimum_required(VERSION 3.20)

project(TrafficManagementSystem 
    VERSION 1.0 
    DESCRIPTION "Multithreaded Traffic Intersection Controller"
    LANGUAGES CXX
)

add_executable(traffic_management_system
    .devcontainer/src/main.cpp
    .devcontainer/src/signal_color.cpp
    .devcontainer/src/intersection_controller.cpp
)

# C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

target_include_directories(traffic_management_system
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/.devcontainer/lib/include"
)

target_compile_features(traffic_management_system
    PRIVATE
        cxx_std_23
)

# Link threading library
target_link_libraries(traffic_management_system
    PRIVATE
    Threads::Threads
)

# Find system threading library
set(THREADS_PREFER_PTHREAD_FLAG TRUE)

# Threading support
find_package(Threads REQUIRED)

# Compiler warnings
target_compile_options(traffic_management_system
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

enable_testing()
add_subdirectory(.devcontainer/tests)