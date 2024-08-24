cmake_minimum_required(VERSION 3.20)

project(
    GuidanceServer
    VERSION 1.0
    DESCRIPTION "Guidance Server"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)

find_package(Boost 1.74.0)
include_directories(${Boost_INCLUDE_DIRS})

# include(FetchContent)
# 
# FetchContent_Declare(
#     ixblue_stdbin_decoder
#     GIT_REPOSITORY https://github.com/ixblue/ixblue_stdbin_decoder.git
#     GIT_TAG 0.2.0
# )
# FetchContent_MakeAvailable(ixblue_stdbin_decoder)
# 
# FetchContent_Declare(
#     GeographicLib
#     GIT_REPOSITORY https://github.com/geographiclib/geographiclib.git
#     GIT_TAG v2.3
# )
# FetchContent_MakeAvailable(GeographicLib)

include_directories(/usr/local/include ${CMAKE_SOURCE_DIR}/include)

find_package(ixblue_stdbin_decoder REQUIRED)
find_package(GeographicLib REQUIRED)

add_library(GuidanceServerLib
    ${PROJECT_SOURCE_DIR}/src/db_client.cpp
    ${PROJECT_SOURCE_DIR}/src/http_session.cpp
    ${PROJECT_SOURCE_DIR}/src/imu_client.cpp
    ${PROJECT_SOURCE_DIR}/src/imu_state.cpp
    ${PROJECT_SOURCE_DIR}/src/listener.cpp
    ${PROJECT_SOURCE_DIR}/src/shared_state.cpp
    ${PROJECT_SOURCE_DIR}/src/websocket_session.cpp
)
target_link_libraries(GuidanceServerLib ixblue_stdbin_decoder)
target_link_libraries(GuidanceServerLib GeographicLib)

add_executable(GuidanceServerExec ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_link_libraries(GuidanceServerExec ixblue_stdbin_decoder)
target_link_libraries(GuidanceServerExec GeographicLib)
target_link_libraries(GuidanceServerExec GuidanceServerLib)
