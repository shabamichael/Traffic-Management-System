find_package(GTest REQUIRED)

add_executable(traffic_tests
    IntersectionControllerTest.cpp
    ../src/intersection_controller.cpp
    ../src/signal_color.cpp
)

target_include_directories(traffic_tests
    PRIVATE
        "${PROJECT_SOURCE_DIR}/.devcontainer/lib/include"
)

target_link_libraries(traffic_tests
    PRIVATE
        GTest::gtest_main
        Threads::Threads
)

include(GoogleTest)

gtest_discover_tests(traffic_tests)