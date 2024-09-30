cmake_minimum_required(VERSION 3.20)

project(
    NavigationServer
    VERSION 1.0
    DESCRIPTION "Navigation Server"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)

include_directories(${PROJECT_SOURCE_DIR}/include)

find_package(Boost 1.82.0 COMPONENTS thread REQUIRED)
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

add_library(NavigationServerLib
    ${PROJECT_SOURCE_DIR}/src/db_client.cpp
    ${PROJECT_SOURCE_DIR}/src/http_session.cpp
    ${PROJECT_SOURCE_DIR}/src/imu_client.cpp
    ${PROJECT_SOURCE_DIR}/src/imu_state.cpp
    ${PROJECT_SOURCE_DIR}/src/listener.cpp
    ${PROJECT_SOURCE_DIR}/src/navigation_state.cpp
    ${PROJECT_SOURCE_DIR}/src/odometer.cpp
    ${PROJECT_SOURCE_DIR}/src/shared_state.cpp
    ${PROJECT_SOURCE_DIR}/src/utils.cpp
    ${PROJECT_SOURCE_DIR}/src/websocket_session.cpp
    ${PROJECT_SOURCE_DIR}/src/serial/serial.cpp
    ${PROJECT_SOURCE_DIR}/src/serial/antenna.cpp
)
target_link_libraries(NavigationServerLib ixblue_stdbin_decoder)
target_link_libraries(NavigationServerLib GeographicLib)
target_link_libraries(NavigationServerLib ${SQLite3_LIBRARIES})
target_link_libraries(NavigationServerLib Boost::thread)
if(APPLE)
  target_link_libraries(NavigationServerLib
  "-framework Foundation"
  "-framework IOKit"
  )
endif()

add_executable(NavigationServerExec ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_link_libraries(NavigationServerExec NavigationServerLib)
