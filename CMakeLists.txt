cmake_minimum_required(VERSION 3.21)
project(OUEEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(oue_engine
    engine/cpp/src/main.cpp
    engine/cpp/src/renderer.cpp
)

target_include_directories(oue_engine PRIVATE engine/cpp/include)
target_link_libraries(oue_engine PRIVATE raylib)

if(MSVC)
    target_compile_options(oue_engine PRIVATE /W4 /permissive-)
else()
    target_compile_options(oue_engine PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_custom_command(TARGET oue_engine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/engine/cpp/shaders
            $<TARGET_FILE_DIR:oue_engine>/shaders
)
