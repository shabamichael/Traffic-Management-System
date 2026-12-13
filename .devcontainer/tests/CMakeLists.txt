find_package(GTest REQUIRED)
find_package(SQLite3 REQUIRED)

file(GLOB_RECURSE TRAFFIC_TEST_SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cxx"
)

if(NOT TRAFFIC_TEST_SOURCES)
    message(FATAL_ERROR
        "No C++ test source files found in ${CMAKE_CURRENT_SOURCE_DIR}"
    )
endif()

add_executable(traffic_tests
    ${TRAFFIC_TEST_SOURCES}
)

target_include_directories(traffic_tests
    PRIVATE
        "${PROJECT_SOURCE_DIR}/lib/include"
)

target_link_libraries(traffic_tests
    PRIVATE
        GTest::gtest_main
        GTest::gmock
        SQLite::SQLite3
)

include(GoogleTest)

gtest_discover_tests(traffic_tests)