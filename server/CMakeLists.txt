cmake_minimum_required(VERSION 3.20)

project(
    NavigationServer
    VERSION 1.0
    DESCRIPTION "Navigation Server"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

find_package(Boost 1.82.0 REQUIRED)
include_directories(${Boost_INCLUDE_DIRS})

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

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/b514bdc898e2951020cbdca1304b75f5950d1f59.zip
)
FetchContent_MakeAvailable(googletest)

add_library(NavigationServerLib
    ${PROJECT_SOURCE_DIR}/src/clients/database.cpp
    ${PROJECT_SOURCE_DIR}/src/clients/imu.cpp
    ${PROJECT_SOURCE_DIR}/src/clients/odometer.cpp
    ${PROJECT_SOURCE_DIR}/src/clients/serial.cpp
    ${PROJECT_SOURCE_DIR}/src/clients/tcp.cpp
    ${PROJECT_SOURCE_DIR}/src/server/http_session.cpp
    ${PROJECT_SOURCE_DIR}/src/server/listener.cpp
    ${PROJECT_SOURCE_DIR}/src/server/websocket_session.cpp
    ${PROJECT_SOURCE_DIR}/src/server/websocket_state.cpp
    ${PROJECT_SOURCE_DIR}/src/imu_state.cpp
    ${PROJECT_SOURCE_DIR}/src/navigation_state.cpp
    ${PROJECT_SOURCE_DIR}/src/point2d.cpp
    ${PROJECT_SOURCE_DIR}/src/point3d.cpp
    ${PROJECT_SOURCE_DIR}/src/utils.cpp
)
target_link_libraries(NavigationServerLib ixblue_stdbin_decoder)
target_link_libraries(NavigationServerLib GeographicLib)
target_link_libraries(NavigationServerLib ${SQLite3_LIBRARIES})
if(APPLE)
  target_link_libraries(NavigationServerLib
  "-framework Foundation"
  "-framework IOKit"
  )
endif()
target_compile_options(NavigationServerLib PRIVATE -Wall -Wextra -Wpedantic -Werror)

add_executable(NavigationServerExec ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_link_libraries(NavigationServerExec NavigationServerLib)
target_compile_options(NavigationServerExec PRIVATE -Wall -Wextra -Wpedantic -Werror)


# Unit testing
enable_testing()
include(GoogleTest)

add_executable(tests
    ${PROJECT_SOURCE_DIR}/tests/test_imu_state.cpp
    ${PROJECT_SOURCE_DIR}/tests/test_point_2d.cpp
    ${PROJECT_SOURCE_DIR}/tests/test_point_3d.cpp
    ${PROJECT_SOURCE_DIR}/tests/test_utils.cpp
)
target_link_libraries(tests GTest::gtest_main NavigationServerLib)
target_compile_options(tests PRIVATE -Wall -Wextra -Wpedantic -Werror)

include(GoogleTest)
gtest_discover_tests(tests)
