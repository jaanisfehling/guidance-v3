cmake_minimum_required(VERSION 3.20)

project(
    NavigationServer
    VERSION 1.0
    DESCRIPTION "Navigation Server"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build unit test related stuff" OFF)

include_directories(${PROJECT_SOURCE_DIR}/include)

find_package(Boost 1.82.0 REQUIRED)
include_directories(${Boost_INCLUDE_DIRS})
find_package(Boost REQUIRED COMPONENTS log log_setup thread system)

find_package(SQLite3 REQUIRED)
include_directories(${SQLite3_INCLUDE_DIRS})

include(FetchContent)

FetchContent_Declare(
    ixblue_stdbin_decoder
    GIT_REPOSITORY https://github.com/ixblue/ixblue_stdbin_decoder.git
    GIT_TAG 0.2.0
)
FetchContent_MakeAvailable(ixblue_stdbin_decoder)

FetchContent_Declare(
    GeographicLib
    GIT_REPOSITORY https://github.com/geographiclib/geographiclib.git
    GIT_TAG v2.3
)
FetchContent_MakeAvailable(GeographicLib)

if (BUILD_TESTS)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/b514bdc898e2951020cbdca1304b75f5950d1f59.zip
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_library(navigation-lib
    ${PROJECT_SOURCE_DIR}/src/clients/database.cpp
    ${PROJECT_SOURCE_DIR}/src/clients/imu.cpp
    ${PROJECT_SOURCE_DIR}/src/clients/odometer.cpp
    ${PROJECT_SOURCE_DIR}/src/clients/serial.cpp
    ${PROJECT_SOURCE_DIR}/src/clients/tcp.cpp
    ${PROJECT_SOURCE_DIR}/src/nav/imu_state.cpp
    ${PROJECT_SOURCE_DIR}/src/nav/navigation_state.cpp
    ${PROJECT_SOURCE_DIR}/src/nav/point2d.cpp
    ${PROJECT_SOURCE_DIR}/src/nav/point3d.cpp
    ${PROJECT_SOURCE_DIR}/src/server/http_session.cpp
    ${PROJECT_SOURCE_DIR}/src/server/listener.cpp
    ${PROJECT_SOURCE_DIR}/src/server/websocket_session.cpp
    ${PROJECT_SOURCE_DIR}/src/server/websocket_state.cpp
    ${PROJECT_SOURCE_DIR}/src/log.cpp
    ${PROJECT_SOURCE_DIR}/src/utils.cpp
)
target_link_libraries(navigation-lib ixblue_stdbin_decoder)
target_link_libraries(navigation-lib GeographicLib)
target_link_libraries(navigation-lib ${SQLite3_LIBRARIES})
target_link_libraries(navigation-lib Boost::log Boost::log_setup)
if(APPLE)
  target_link_libraries(navigation-lib
  "-framework Foundation"
  "-framework IOKit"
  )
endif()
target_compile_options(navigation-lib PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(navigation-exec ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_link_libraries(navigation-exec navigation-lib)
target_compile_options(navigation-exec PRIVATE -Wall -Wextra -Wpedantic -Werror)


# Unit testing
if (BUILD_TESTS)
    enable_testing()
    include(GoogleTest)

    add_executable(tests
        ${PROJECT_SOURCE_DIR}/tests/test_imu_state.cpp
        ${PROJECT_SOURCE_DIR}/tests/test_point_2d.cpp
        ${PROJECT_SOURCE_DIR}/tests/test_point_3d.cpp
        ${PROJECT_SOURCE_DIR}/tests/test_utils.cpp
    )
    target_link_libraries(tests GTest::gtest_main navigation-lib)
    target_compile_options(tests PRIVATE -Wall -Wextra -Wpedantic -Werror)

    include(GoogleTest)
    gtest_discover_tests(tests)
endif()
