cmake_minimum_required(VERSION 3.29)

project(
    GuidanceServer
    VERSION 1.0
    DESCRIPTION "Guidance Server"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)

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
    MONGO_CXX_DRIVER
    GIT_REPOSITORY https://github.com/mongodb/mongo-cxx-driver.git
    GIT_TAG r3.10.1
)
FetchContent_MakeAvailable(MONGO_CXX_DRIVER)

add_executable(GuidanceServerExecutable
    ${PROJECT_SOURCE_DIR}/src/db_client.cpp
    ${PROJECT_SOURCE_DIR}/src/http_session.cpp
    ${PROJECT_SOURCE_DIR}/src/imu_client.cpp
    ${PROJECT_SOURCE_DIR}/src/imu_state.cpp
    ${PROJECT_SOURCE_DIR}/src/listener.cpp
    ${PROJECT_SOURCE_DIR}/src/main.cpp
    ${PROJECT_SOURCE_DIR}/src/shared_state.cpp
    ${PROJECT_SOURCE_DIR}/src/websocket_session.cpp
)

target_include_directories(GuidanceServerExecutable
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(GuidanceServerExecutable PRIVATE ixblue_stdbin_decoder)
target_link_libraries(GuidanceServerExecutable PRIVATE GeographicLib)
target_link_libraries(GuidanceServerExecutable PRIVATE MONGO_CXX_DRIVER)
