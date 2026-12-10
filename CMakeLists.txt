cmake_minimum_required(VERSION 3.21)
project(OUEEngine VERSION 0.3.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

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
    engine/cpp/src/scene.cpp
    engine/cpp/src/assets.cpp
    engine/cpp/src/save_system.cpp
    engine/cpp/src/game_state.cpp
    engine/cpp/src/physics.cpp
    engine/cpp/src/player_controller.cpp
    engine/cpp/src/ui.cpp
)
target_include_directories(oue_engine PRIVATE engine/cpp/include ${raylib_SOURCE_DIR}/src)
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

include(CTest)
if(BUILD_TESTING)
    add_executable(oue_core_tests
        engine/cpp/tests/core_tests.cpp
        engine/cpp/src/save_system.cpp
        engine/cpp/src/game_state.cpp
        engine/cpp/src/physics.cpp
    )
    target_include_directories(oue_core_tests PRIVATE engine/cpp/include ${raylib_SOURCE_DIR}/src)
    target_link_libraries(oue_core_tests PRIVATE raylib)
    add_test(NAME oue_core_tests COMMAND oue_core_tests)
endif()
