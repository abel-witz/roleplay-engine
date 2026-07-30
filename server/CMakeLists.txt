cmake_minimum_required(VERSION 3.14)
project(my_server LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------
include(FetchContent)

FetchContent_Declare(
    box3d
    GIT_REPOSITORY https://github.com/erincatto/box3d.git
    GIT_TAG        v0.1.0
)
FetchContent_MakeAvailable(box3d)

find_package(Threads REQUIRED)

# ENet installed on the system
find_package(PkgConfig REQUIRED)
pkg_check_modules(ENET REQUIRED libenet)

# ---------------------------------------------------------------------------
# Sources
# Server has no rendering code
# ---------------------------------------------------------------------------
file(GLOB SERVER_SOURCES
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/game/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/util/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/physics/*.cpp"
)

add_executable(my_server ${SERVER_SOURCES})

# Output binary
set_target_properties(my_server PROPERTIES OUTPUT_NAME server)

# ---------------------------------------------------------------------------
# Include directories
# ---------------------------------------------------------------------------
target_include_directories(my_server PRIVATE
    "${CMAKE_SOURCE_DIR}/include"
    ${ENET_INCLUDE_DIRS}
)

# ---------------------------------------------------------------------------
# Link libraries
# ---------------------------------------------------------------------------
target_link_directories(my_server PRIVATE
    ${ENET_LIBRARY_DIRS}
)

target_link_libraries(my_server PRIVATE
    box3d::box3d
    Threads::Threads
    ${ENET_LIBRARIES}
)

# ---------------------------------------------------------------------------
# Convenience targets
# ---------------------------------------------------------------------------
add_custom_target(run
    COMMAND my_server
    DEPENDS my_server
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running server"
)

add_custom_target(clean-server
    COMMAND ${CMAKE_COMMAND} -E remove -f $<TARGET_FILE:my_server>
    COMMENT "Removing server binary"
)