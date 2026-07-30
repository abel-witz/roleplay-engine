cmake_minimum_required(VERSION 3.14)
project(my_app LANGUAGES C CXX)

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
find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

# ENet installed on the system
find_package(PkgConfig REQUIRED)
pkg_check_modules(ENET REQUIRED libenet)

# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------
file(GLOB APP_SOURCES
    "${CMAKE_SOURCE_DIR}/src/glad.c"
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/game/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/input/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/graphics/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/util/*.cpp"
)

add_executable(my_app ${APP_SOURCES})

# Output binary named "app"
set_target_properties(my_app PROPERTIES OUTPUT_NAME app)

# ---------------------------------------------------------------------------
# Include directories
# ---------------------------------------------------------------------------
target_include_directories(my_app PRIVATE
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/include/box3d"
    ${ENET_INCLUDE_DIRS}
)

# ---------------------------------------------------------------------------
# Link libraries
# ---------------------------------------------------------------------------
target_link_directories(my_app PRIVATE
    ${ENET_LIBRARY_DIRS}
)

target_link_libraries(my_app PRIVATE
    box3d::box3d
    glfw
    OpenGL::GL
    Threads::Threads
    ${ENET_LIBRARIES}
)

# ---------------------------------------------------------------------------
# Convenience targets
# ---------------------------------------------------------------------------
add_custom_target(run
    COMMAND my_app
    DEPENDS my_app
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running app"
)

add_custom_target(clean-app
    COMMAND ${CMAKE_COMMAND} -E remove -f $<TARGET_FILE:my_app>
    COMMENT "Removing app binary"
)