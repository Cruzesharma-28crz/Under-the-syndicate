cmake_minimum_required(VERSION 3.16)
project(UnderTheSyndicate VERSION 0.1.0 LANGUAGES CXX)

option(UTS_BUILD_TESTS "Build automated tests" ON)
option(UTS_BUILD_DEMO "Build the PACE policy demo" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uts_engine_foundation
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

if(UTS_BUILD_TESTS)
    enable_testing()
    add_executable(uts_tests
        tests/main.cpp
        tests/pace/pace_tests.cpp
        tests/world/world_tests.cpp
    )
    target_link_libraries(uts_tests PRIVATE uts_engine_foundation)
    add_test(NAME uts_tests COMMAND uts_tests)

    if(UTS_BUILD_DEMO)
        add_test(NAME uts_pace_demo_smoke COMMAND uts_pace_demo)
    endif()
endif()
