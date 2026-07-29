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

# ---------------------------------------------------------------------------
# Sources
# Mirrors: g++ -pthread -o app src/glad.c src/*.cpp src/box3d/*.c
#          src/game/*.cpp src/input/*.cpp src/graphics/*.cpp
# ---------------------------------------------------------------------------
file(GLOB APP_SOURCES
    "${CMAKE_SOURCE_DIR}/src/glad.c"
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/box3d/*.c"
    "${CMAKE_SOURCE_DIR}/src/game/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/input/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/graphics/*.cpp"
)

add_executable(my_app ${APP_SOURCES})

# Output binary named "app" to match the original `run: ./app` target
set_target_properties(my_app PROPERTIES OUTPUT_NAME app)

# ---------------------------------------------------------------------------
# Include directories
# Mirrors: -Iinclude -Iinclude/box3d
# ---------------------------------------------------------------------------
target_include_directories(my_app PRIVATE
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/include/box3d"
)

# ---------------------------------------------------------------------------
# Link libraries
# Mirrors: -pthread -lglfw -lGL, plus the fetched box3d target
# ---------------------------------------------------------------------------
target_link_libraries(my_app PRIVATE
    box3d::box3d
    glfw
    OpenGL::GL
    Threads::Threads
)

# ---------------------------------------------------------------------------
# Convenience targets (mirrors `run:` and `clean:` from the Makefile)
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