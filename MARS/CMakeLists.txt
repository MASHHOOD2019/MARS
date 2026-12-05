cmake_minimum_required(VERSION 3.20)
project(MARS_PlanetExplorer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Try finding locally installed raylib first (e.g. via vcpkg or system install)
find_package(raylib 5.0 QUIET)

if(NOT raylib_FOUND)
    message(STATUS "raylib not found locally; fetching raylib 5.5 via FetchContent...")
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
endif()

set(MARS_HEADERS
    Headers/AppExceptions.h
    Headers/Application.h
    Headers/CelestialBody.h
    Headers/Explorable.h
    Headers/FileHandler.h
    Headers/Location.h
    Headers/Planet.h
    Headers/PlanetExplorer.h
    Headers/PlanetMapper.h
    Headers/SolarSystem.h
    Headers/Star.h
    Headers/UIManager.h
)

set(MARS_SOURCES
    Source/main.cpp
    Source/Application.cpp
    Source/CelestialBody.cpp
    Source/FileHandler.cpp
    Source/Location.cpp
    Source/Planet.cpp
    Source/PlanetExplorer.cpp
    Source/SolarSystem.cpp
    Source/Star.cpp
    Source/UIManager.cpp
)

add_executable(MARS ${MARS_SOURCES} ${MARS_HEADERS})

target_include_directories(MARS PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Headers)
target_link_libraries(MARS PRIVATE raylib)

if(WIN32)
    target_link_libraries(MARS PRIVATE winmm opengl32 gdi32)
    target_compile_definitions(MARS PRIVATE _CRT_SECURE_NO_WARNINGS NOMINMAX WIN32_LEAN_AND_MEAN)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT MARS)
endif()

# Copy Assets and Data next to the built executable
add_custom_command(TARGET MARS POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/Assets
        $<TARGET_FILE_DIR:MARS>/Assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/Data
        $<TARGET_FILE_DIR:MARS>/Data
)
