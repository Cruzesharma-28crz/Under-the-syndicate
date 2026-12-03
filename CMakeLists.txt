cmake_minimum_required(VERSION 3.16)
project(UnderTheSyndicate VERSION 0.2.0 LANGUAGES CXX)

option(UTS_BUILD_TESTS "Build automated tests" ON)
option(UTS_BUILD_DEMO "Build the PACE policy demo" ON)
option(UTS_BUILD_GAME_APP "Build the SDL2 game application" ON)
option(UTS_FETCH_SDL2 "Fetch SDL2 when no system package is available" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uts_engine_foundation
    engine/core/Logger.cpp
    engine/core/Config.cpp
    engine/core/Time.cpp
    engine/pace/PolicyEvaluator.cpp
    engine/pace/AdaptiveController.cpp
    engine/pace/SimulationScheduler.cpp
    engine/world/ChunkManager.cpp
)
target_include_directories(uts_engine_foundation PUBLIC engine)

if(MSVC)
    target_compile_options(uts_engine_foundation PRIVATE /W4 /permissive-)
else()
    target_compile_options(uts_engine_foundation PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(UTS_BUILD_DEMO)
    add_executable(uts_pace_demo tools/pace_demo/main.cpp)
    target_link_libraries(uts_pace_demo PRIVATE uts_engine_foundation)
endif()

if(UTS_BUILD_GAME_APP)
    find_package(SDL2 QUIET CONFIG)
    if(NOT TARGET SDL2::SDL2 AND UTS_FETCH_SDL2)
        include(FetchContent)
        set(SDL_SHARED OFF CACHE BOOL "" FORCE)
        set(SDL_STATIC ON CACHE BOOL "" FORCE)
        set(SDL_TEST OFF CACHE BOOL "" FORCE)
        set(SDL_TESTS OFF CACHE BOOL "" FORCE)
        set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(SDL2
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG release-2.30.11
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(SDL2)
    endif()

    if(TARGET SDL2::SDL2)
        set(UTS_SDL_TARGET SDL2::SDL2)
    elseif(TARGET SDL2-static)
        set(UTS_SDL_TARGET SDL2-static)
    elseif(TARGET SDL2)
        set(UTS_SDL_TARGET SDL2)
    else()
        message(FATAL_ERROR "SDL2 is required for UTS_BUILD_GAME_APP. Install SDL2 or enable UTS_FETCH_SDL2.")
    endif()

    find_package(OpenGL REQUIRED)

    add_library(uts_renderer engine/render/LegacyRenderer.cpp)
    target_include_directories(uts_renderer PUBLIC engine)
    target_link_libraries(uts_renderer PUBLIC OpenGL::GL)

    add_library(uts_platform_sdl engine/platform/sdl/SdlApplication.cpp)
    target_include_directories(uts_platform_sdl PUBLIC engine)
    target_link_libraries(uts_platform_sdl PUBLIC uts_engine_foundation ${UTS_SDL_TARGET} OpenGL::GL)

    add_executable(under_the_syndicate game/main.cpp)
    target_compile_definitions(under_the_syndicate PRIVATE SDL_MAIN_HANDLED)
    target_link_libraries(under_the_syndicate PRIVATE uts_platform_sdl uts_renderer)
endif()

if(UTS_BUILD_TESTS)
    enable_testing()
    add_executable(uts_tests
        tests/main.cpp
        tests/core/core_tests.cpp
        tests/pace/pace_tests.cpp
        tests/world/world_tests.cpp
    )
    target_link_libraries(uts_tests PRIVATE uts_engine_foundation)
    add_test(NAME uts_tests COMMAND uts_tests)

    if(UTS_BUILD_DEMO)
        add_test(NAME uts_pace_demo_smoke COMMAND uts_pace_demo)
    endif()
endif()
